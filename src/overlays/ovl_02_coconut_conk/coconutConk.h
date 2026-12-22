#ifndef COCONUTCONK_H
#define COCONUTCONK_H

// Coconut Conk (overlay coconut_conk). One player against three.
//
// The solo player (group 0) moves left and right along the ground. The other three start up
// high, where landing a ground pound drops a coconut at their position. At most three drops
// are in play at once.
//
// If no coconut hits the solo player before the time runs out, the solo player wins 10
// coins. Otherwise each of the other three wins 10.
//
// The screen has two views. View 1 holds the game and view 0 holds a separate picture.
//
// Game phases: 0 the solo player arrives, 1 start message, 2 playing, 3 finish, 4 results,
// 5 exit.
//
// coconutConk_Slots is one table of 50 slots. The arrays at 6 (trees), 12 (coconuts),
// 21 (solo object) and 22 (the team) are parts of it.
//
// COM team players wander at random. When all three are COM, the nearest one also times a
// drop once the solo player has been slow for long enough.
//
// Unnamed shared functions used (meanings inferred from use):
//   func_8001Cxxx_main  model flags and motions (flag 4 hides a model)
//   func_8000Bxxx_main  2D sprite creation, position and priority
//   MgPlayerMain  shared player movement
//   func_800E1xxx_minigame and func_800E5xxx_minigame  player setup and motions

typedef struct CoconutConkSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 unused_04;
    /* 0x06 */ s16 comWait;
    /* 0x08 */ s16 comStick;
    /* 0x0A */ s16 unused_0A;
    /* 0x0C */ s16 unused_0C;
    /* 0x0E */ s16 unused_0E;
    /* 0x10 */ s16 unused_10;
    /* 0x12 */ s16 unused_12;
    /* 0x14 */ s16 unused_14;
    /* 0x16 */ s16 unused_16;
    /* 0x18 */ f32 animFrame;
    /* 0x1C */ s32 unused_1C;
    /* 0x20 */ s32 unused_20;
    /* 0x24 */ s32 unused_24;
    /* 0x28 */ s32 unused_28;
    /* 0x2C */ s32 unused_2C;
    /* 0x30 */ s32 unused_30;
    /* 0x34 */ s32 unused_34;
    /* 0x38 */ s32 unused_38;
    /* 0x3C */ s32 unused_3C;
    /* 0x40 */ s16 unused_40;
    /* 0x42 */ s16 unused_42;
    /* 0x44 */ Vec unused_44;
    /* 0x50 */ Vec unused_50;
    /* 0x5C */ Vec unused_5C;
    /* 0x68 */ f32 unused_68;
    /* 0x6C */ f32 unused_6C;
    /* 0x70 */ f32 unused_70;
    /* 0x74 */ f32 unused_74;
    /* 0x78 */ Vec unused_78;
} CoconutConkSlot; // sizeof 0x84

typedef struct CoconutConkBoundsWork {
    /* 0x00 */ u8 unk00[3];
    /* 0x03 */ u8 unused03;
    /* 0x04 */ u8 unused04;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u16 unused06;
    /* 0x08 */ u8 unk08[0xB4 - 8];
} CoconutConkBoundsWork;

typedef struct CoconutConkObjState {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 state;
    /* 0x06 */ char unk06[6];
    /* 0x0C */ s16 comTimer;
    /* 0x0E */ s16 resultF;
    /* 0x10 */ char unk10[6];
    /* 0x16 */ s16 treeTimer;
    /* 0x18 */ f32 prevX;
    /* 0x1C */ char unk1C[0x68];
} CoconutConkObjState; // sizeof 0x84

typedef struct CoconutConkTreeState {
    char pad0[4];
    s16 state;
} CoconutConkTreeState;

// The coconuts read the same slot memory as the solo player, with their own meanings.
typedef struct CoconutConkCoconut {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 state; // 0 off, 1 appearing, 2 falling, 3 landed, 4 hit the solo player
    /* 0x06 */ s16 timer;
    /* 0x08 */ char unk8[0x10];
    /* 0x18 */ f32 fallSpeed;
} CoconutConkCoconut;

typedef struct CoconutConkSoloWork {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 input;
    /* 0x06 */ s16 comWait;
    /* 0x08 */ s16 introStep;
    /* 0x0A */ s16 squashStep;
    /* 0x0C */ s16 soundCount;
    /* 0x0E */ char unkE[0xA];
    /* 0x18 */ f32 velocity;
    /* 0x1C */ f32 jumpSpeed;
    /* 0x20 */ f32 alpha;
    /* 0x24 */ f32 scaleZ;
    /* 0x28 */ f32 scaleX;
} CoconutConkSoloWork;

typedef struct CoconutConkSetupWork {
    /* 0x00 */ char unk00[0xEC];
    /* 0xEC */ s32 unkEC;
} CoconutConkSetupWork;

typedef struct CoconutConkView {
    /* 0x00 */ f32 scissor[4];
    /* 0x10 */ f32 viewport[6];
    /* 0x28 */ f32 fov;
} CoconutConkView; // sizeof 0x2C

typedef struct CoconutConkPulse {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s16 state;
    /* 0x06 */ char unk06[0x16];
    /* 0x1C */ f32 scaleA;
    /* 0x20 */ f32 scaleB;
} CoconutConkPulse;

typedef struct CoconutConkPlayerWork {
    /* 0x00 */ char unk00[0x3C];
    /* 0x3C */ f32 dir;
    /* 0x40 */ char unk40[0x10];
    /* 0x50 */ u16 flags;
    /* 0x52 */ char unk52[2];
    /* 0x54 */ s8 contact;
    /* 0x55 */ char unk55[7];
    /* 0x5C */ s32 action;
} CoconutConkPlayerWork;

extern u8 coconutConk_Phase;
extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];
extern CoconutConkSlot coconutConk_Slots[50];
extern void *coconutConk_FaceData[3];
extern s16 coconutConk_FaceAnim;
extern s32 coconutConk_PanelAnimFiles[];
extern s16 coconutConk_PanelAnims[];
extern f32 coconutConk_PanelTime;
extern u8 D_800D6A90_main;
extern char coconutConk_PanelPartName[];
extern CoconutConkObjState coconutConk_Trees[];
extern CoconutConkObjState coconutConk_Coconuts[];
extern s16 coconutConk_FrameSpriteData;
extern s16 coconutConk_FrameSprite;
extern f32 coconutConk_FrameX;
extern f32 coconutConk_FrameY;
extern s32 coconutConk_FacePartNames[];
extern HuSprite_Unk84_Struct *coconutConk_PanelImage;
extern s16 coconutConk_PanelSpriteData;
extern s16 coconutConk_PanelSprite;
extern f32 coconutConk_PanelX;
extern f32 coconutConk_PanelY;
extern f32 coconutConk_PulseScaleA;
extern f32 coconutConk_PulseScaleB;
extern omObjData *coconutConk_SoloSlot;
extern s16 coconutConk_SlowTimer;
extern s16 coconutConk_MoveVolume;
extern u8 coconutConk_UsedStarts[];
extern u8 coconutConk_SoloHitF;
extern s8 coconutConk_ActiveDrops;
extern s16 coconutConk_Timer;
extern s16 coconutConk_MovePitch;
extern s16 coconutConk_SoundTimer;
extern u8 coconutConk_ReadyStep;
extern u8 coconutConk_ComTeamCount;
extern s16 coconutConk_ComPatience;
extern u8 coconutConk_UsedStartCount;
extern s16 coconutConk_MoveSoundId;
extern f32 coconutConk_TreeX[];
extern s16 D_800EC1B8_minigame;
extern s16 D_800EC280_minigame;
extern u16 D_800EBE28_minigame;
extern const s16 coconutConk_PreloadChars[];
extern u8 coconutConk_FlowData[];
extern CoconutConkObjState coconutConk_Team[];
extern omObjData *D_800EC598_minigame[];
extern CoconutConkView coconutConk_Views[];
extern s16 coconutConk_SoloInput;
extern s32 D_800A178C_main[][6];
extern u16 coconutConk_FaceFiles[][3];
extern s16 coconutConk_SoloHitSound;
extern omObjData *D_800EC1C0_minigame[];
extern f32 D_800EB73C_minigame;
extern CoconutConkPulse coconutConk_Pulse;
extern s16 coconutConk_LandSound;
extern s16 coconutConk_HitSound;
extern s16 coconutConk_MoveSound;
extern s32 coconutConk_VoiceBanks[];
extern s8 coconutConk_MoveVolumeByte;
extern s32 D_800EBE24_minigame;

void coconutConk_Init(void);
void coconutConk_UpdateCoconut(omObjData *obj);
void coconutConk_ComSolo(omObjData *obj);
void coconutConk_ComTeam(omObjData *obj);
void coconutConk_Exit(omObjData *obj);
void coconutConk_InitBounds(omObjData *obj);
void coconutConk_InitPanel(omObjData *obj);
void coconutConk_InitFrame(omObjData *obj);
void coconutConk_InitPulse(omObjData *obj);
void coconutConk_InitPanelModel(omObjData *obj);
void HuTexSizeGet(void *, void *);
void Hu3DModelObjTexScrollSet(s16, s32, f32, u16, u16, char *, s32);
void coconutConk_UpdatePanelModel(omObjData *obj);
void coconutConk_InitTree(omObjData *obj);
void coconutConk_InitCoconut(omObjData *obj);
void espAttrSet(u16, s32);
void coconutConk_DrawPanel(Gfx **gfxp, s32 unused1, s32 unused2);
void coconutConk_UpdatePulse(omObjData *obj);
void coconutConk_InitSolo(omObjData *obj);
void coconutConk_CreateTeam(void);
void coconutConk_UpdateGame(omObjData *obj);
void MgFlowStateSet(s32);
void MgFlowInit(void *);
void coconutConk_InitViewports(void);
void coconutConk_InitTeamPlayer(omObjData *obj);
f32 coconutConk_WrapAngle(f32 angle, f32 delta);
void MgFloorTiltScaleSet(omObjData *, f32);
void MgFloorSlowdownSet(omObjData *, f32);
void MgFloorGripSet(omObjData *, f32);
void MgObjBoxSet(omObjData *, f32, f32, f32, f32, f32);
void HuAudFXPanSet(s16, s16);
void MgPlayerEffectPlay(omObjData *, s32, f32, f32, f32, f32, f32);
void coconutConk_ReadSoloStick(omObjData *obj);
void coconutConk_MoveSoloIntro(omObjData *obj);
void coconutConk_MoveSolo(omObjData *obj);
void coconutConk_CheckSoloHit(omObjData *obj);
void MgPlayerMain(omObjData *);
void coconutConk_UpdateTeamPlayer(omObjData *obj);
void MgPlayerMotionRegister(omObjData *, s32, s32, s32, s32);
void MgPlayerHitFlagSet(omObjData *, s32, s32);
void coconutConk_OverlayMain(void);
void coconutConk_ClearSlots(void);
void coconutConk_ClearInput(s32 playerNo);
void coconutConk_SetPhase(u8 phase);
f32 coconutConk_ApplyGravity(f32 height, f32 *speed, f32 gravity);
void coconutConk_SetSoloFace(omObjData *obj, u8 anim);
void coconutConk_UpdateBounds(void);
void coconutConk_CreateBounds(void);
void coconutConk_UpdatePanel(void);
void coconutConk_CreatePanel(void);
void coconutConk_UpdateFrame(void);
void coconutConk_CreateFrame(void);
void coconutConk_CreatePanelModel(void);
void coconutConk_CreatePulse(void);
void coconutConk_UpdateTree(omObjData *obj);
void coconutConk_CreateTrees(void);
void coconutConk_RunCoconut(omObjData *obj);
void coconutConk_CreateCoconuts(void);
void coconutConk_UpdateSoloCom(omObjData *obj);
void coconutConk_UpdateSolo(omObjData *obj);
void coconutConk_CreateSolo(void);
void coconutConk_UpdateTeamCom(omObjData *obj);
void coconutConk_UpdateTeamHuman(omObjData *obj);
void coconutConk_CheckDrop(omObjData *obj);
void coconutConk_InitCameraViews(void);
void coconutConk_WaitExitFade(omObjData *obj);
void coconutConk_CheckPracticeQuit(omObjData *obj);
void coconutConk_InitGame(omObjData *obj);
void coconutConk_EmptyStub(void);

#endif
