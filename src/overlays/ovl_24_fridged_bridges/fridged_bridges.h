#ifndef FRIDGED_BRIDGES_H
#define FRIDGED_BRIDGES_H

// Fridged Bridges (minigame 0x24's overlay): a four player race on a split screen, one
// course per player. Three bridge sections sink at the start. The player carries a bridge
// piece to a gap, where it drops into the water and that section rises again, then goes
// back for the next one. The first player to reach the far end after that wins 10 coins;
// if several arrive on the same frame, one is picked at random. After 5400 frames with
// nobody there, there is no winner. Fish jump across the path and push players, and a
// player who falls in freezes and is carried back by a rescuer.
//
// Ground values under a player (the groundType field): 0x200, 0x300 and 0x400 are where
// the first, second and third piece is put down, and 0x600 is the goal.
//
// Player states: 0 control locked, 1 normal, 2 falling, 3 frozen in the water.

typedef struct MinigameVtx16 {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} MinigameVtx16; // sizeof 0x6

typedef struct FridgedPlayerData {
    /* 0x00 */ u16 state;
    /* 0x02 */ s16 player;
    /* 0x04 */ u16 motion;
    /* 0x06 */ s16 reachedGoal;
    /* 0x08 */ f32 velX;
    /* 0x0c */ f32 velZ;
    /* 0x10 */ f32 accelX;
    /* 0x14 */ f32 accelZ;
    /* 0x18 */ char unk18[0x4];
    /* 0x1c */ s16 groundType;
    /* 0x1e */ s16 cpuPath;
    /* 0x20 */ u16 cpuPoint;
    /* 0x22 */ s16 cpuDir;
    /* 0x24 */ u16 piecesPlaced;
    /* 0x26 */ u16 piecesTaken;
    /* 0x28 */ u16 carrying;
    /* 0x2a */ char unk2A[2];
    /* 0x2c */ omObjData *cameraObj;
    /* 0x30 */ omObjData *rescueObj;
    /* 0x34 */ f32 fallVelX;
    /* 0x38 */ f32 fallVelY;
    /* 0x3c */ f32 fallVelZ;
    /* 0x40 */ f32 bobAngle;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ u16 stepTimer;
    /* 0x4a */ u16 slideTimer;
    /* 0x4c */ f32 cpuSpeedRate;
    /* 0x50 */ f32 iceScale;
    /* 0x54 */ u16 iceTimer;
    /* 0x56 */ u16 bumped;
    /* 0x58 */ u16 bumpTimer;
    /* 0x5a */ char unk5A[2];
    /* 0x5c */ f32 safeX;
    /* 0x60 */ f32 safeY;
    /* 0x64 */ f32 safeZ;
    /* 0x68 */ u16 safeGround;
    /* 0x6a */ u16 cpuReverseTimer;
} FridgedPlayerData;

typedef struct FridgedIceWork {
    /* 0x00 */ u16 state;
    /* 0x02 */ u16 timer;
    /* 0x04 */ omObjData *player;
    /* 0x08 */ u16 blinked;
    /* 0x0A */ s16 se;
} FridgedIceWork;

typedef struct FridgedChildWork {
    /* 0x00 */ omObjData *parent;
    /* 0x04 */ s32 timer;
    /* 0x08 */ f32 speed;
} FridgedChildWork;

typedef struct FridgedBridgesStateWork {
    /* 0x00 */ u16 state;
} FridgedBridgesStateWork;

typedef struct FridgedCamPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
} FridgedCamPos;

typedef struct FridgedBobWork {
    /* 0x00 */ char unk00[0x40];
    /* 0x40 */ f32 angle;
} FridgedBobWork;

typedef struct FridgeData {
    s16 unk0;
    s16 player;
    u16 state;
} FridgeData;

typedef struct FbIce {
    char pad0[2];
    s16 player;
    char pad4[0x24];
    u16 state;
    char pad2A[0x1A];
    f32 scale;
} FbIce;

typedef struct FbNode {
    char pad0[0x40];
    Vec scale;
} FbNode;

typedef struct FbScroll {
    f32 u;
    f32 v;
} FbScroll;

typedef struct FbScrollStep {
    u16 a;
    u16 b;
} FbScrollStep;

typedef struct FBCamBuf {
    u8 unk[0xC18];
} FBCamBuf;

typedef struct FridgedFishPath {
    /* 0x00 */ FridgedCamPos pos[2];
} FridgedFishPath;

typedef struct FridgedFishWork {
    /* 0x00 */ u16 state;
    /* 0x02 */ u16 index;
    /* 0x04 */ s16 end;
    /* 0x06 */ u16 waitTimer;
    /* 0x08 */ f32 dist;
    /* 0x0C */ f32 arcRate;
    /* 0x10 */ f32 traveled;
    /* 0x14 */ f32 speed;
    /* 0x18 */ f32 returnAngle;
} FridgedFishWork;

typedef struct FridgedHit {
    /* 0x00 */ f32 dist[9];
    /* 0x24 */ u16 type[9];
    /* 0x38 */ Vec pos;
} FridgedHit;

typedef struct FridgedCamState {
    /* 0x00 */ f32 rotY;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 fov;
    /* 0x10 */ f32 farValue;
    /* 0x14 */ f32 nearValue;
    /* 0x18 */ char unk18[0xC00];
} FridgedCamState; // sizeof 0xC18

typedef struct FridgedDrawModel {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ s16 active;
    /* 0x12 */ char unk12[0x2A];
    /* 0x3C */ void **dlist;
    /* 0x40 */ char unk40[0x9C];
} FridgedDrawModel; // sizeof 0xDC

typedef struct FridgedGfxCmd {
    /* 0x00 */ u32 w0;
    /* 0x04 */ void *w1;
} FridgedGfxCmd;

typedef struct FridgedDrawCone {
    /* 0x00 */ f32 rot;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 fov;
    /* 0x10 */ f32 len;
    /* 0x14 */ f32 offset;
} FridgedDrawCone; // sizeof 0x18

typedef struct FridgedDrawSet {
    /* 0x000 */ FridgedDrawCone cone;
    /* 0x018 */ u16 count[3];
    /* 0x020 */ FridgedDrawModel model[3];
    /* 0x2B4 */ char unk2B4[4];
    /* 0x2B8 */ FridgedGfxCmd gfx[3][100];
} FridgedDrawSet;

typedef struct FridgedCenterWork {
    /* 0x00 */ u16 index;
    /* 0x04 */ omObjData *target;
} FridgedCenterWork;

typedef struct FridgedOwnerWork {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ u16 index;
    /* 0x04 */ char unk04[0x28];
    /* 0x2C */ omObjData *center;
} FridgedOwnerWork;

typedef struct FridgedVec3s {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} FridgedVec3s;

typedef struct FridgedGrid {
    /* 0x00 */ s32 numX;
    /* 0x04 */ s32 numZ;
    /* 0x08 */ f32 sizeX;
    /* 0x0C */ f32 sizeZ;
    /* 0x10 */ void *unk10;
    /* 0x14 */ s16 *unk14;
    /* 0x18 */ s16 *unk18;
    /* 0x1C */ s16 *unk1C;
    /* 0x20 */ void *unk20;
} FridgedGrid; // sizeof 0x24

typedef struct UnkHmfXform20A20 {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec rot;
    /* 0x20 */ Vec scale;
} UnkHmfXform20A20;

extern s32 fridgedBridges_ResultObj;
extern s32 fridgedBridges_IntroObj;
extern s16 fridgedBridges_RaceOver;
extern s16 fridgedBridges_Winner;
extern f32 fridgedBridges_ScreenOrigins[][2];
extern omObjData *fridgedBridges_FishObjs[];
extern omObjData *fridgedBridges_BridgesObj;
extern omObjData **fridgedBridges_PlayerObjs;
extern u16 fridgedBridges_CameraPathIndex;
extern FridgedCamPos fridgedBridges_CameraPath[4][12];
extern f32 fridgedBridges_PiecePos[][2];
extern s16 fridgedBridges_SinkSePlayed;
extern const char fridgedBridges_ItemHookName[];
extern u8 D_800D6A90_main;
extern s32 fridgedBridges_SeaScrollFlags[];
extern FbScrollStep fridgedBridges_SeaScrollSizes[];
extern FbScroll fridgedBridges_SeaScrollPos[];
extern s16 fridgedBridges_CameraMasks[];
extern s32 fridgedBridges_CourseModelFiles[];
extern s32 fridgedBridges_SeaModelFiles[];
extern FridgedCamPos fridgedBridges_CpuPathBase[3][12];
extern FridgedCamPos fridgedBridges_CpuPaths[4][3][12];
extern FridgedCamPos fridgedBridges_CameraPathBase[12];
extern f32 D_800CCF98_main[];
extern f32 D_800D4198_main[];
extern s16 D_800EB930_minigame;
extern s16 D_800EB932_minigame;
extern u8 D_800EBEB0_minigame[];
extern u8 fridgedBridges_FlowData[];
extern omObjData *fridgedBridges_CourseObj;
extern FridgedCamPos fridgedBridges_BridgePos[][3];
extern u8 fridgedBridges_FlowWinner;
extern u16 fridgedBridges_ExitStarted;
extern s16 fridgedBridges_IntroState;
extern s16 fridgedBridges_ResultState;
extern FridgedFishPath fridgedBridges_FishPaths[];
extern Vec fridgedBridges_StartPos[];
extern u16 fridgedBridges_CameraPanDone[];
extern FridgedCamPos fridgedBridges_BridgePosBase[3];
extern FridgedCamPos fridgedBridges_PiecePosBase;
extern s32 D_800A178C_main[][6];
extern f32 fridgedBridges_CharScale[];
extern Vec fridgedBridges_WinnerPos[];
extern f32 fridgedBridges_ResultZoomStep;
extern Vec fridgedBridges_ResultRotStep;
extern u16 fridgedBridges_ResultZoomTimer;
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];
extern u16 fridgedBridges_GapGroundTypes[];
extern s32 fridgedBridges_IntroPickupDone;
extern u16 fridgedBridges_SplashModels[][12];
extern u16 fridgedBridges_SplashUsed[][12];
extern void (*fridgedBridges_SplashFuncs[])(omObjData *);
extern s32 fridgedBridges_SplashTimes[];
extern FridgedGrid *Hu3DGridTbl;
extern omObjData *fridgedBridges_SplashRootObj;
extern s32 fridgedBridges_SplashModelFiles[];
extern s32 D_800C9940_main;
extern HuCamera *D_800D10F4_main;
extern s16 D_800D418E_main;
extern Mtx *MTXBuf;
extern s16 MTXBufNum;

void fridgedBridges_PlayerInit(omObjData *obj, s16 player);
s32 fridgedBridges_PointInFace(Vec *pos, s16 *indices, MinigameVtx16 *verts);
void fridgedBridges_GameMain(omObjData *obj);
void Hu3DCam3DToViewport(s16, Vec *, f32 *);
void fridgedBridges_PlayerMove(omObjData *obj);
void fridgedBridges_PlayerWait(void);
void fridgedBridges_PlayerMotionRestore(omObjData *obj);
void fridgedBridges_PieceDrop(omObjData *obj);
s32 *omGetGroupMemberList(s32);
void fridgedBridges_PieceSpawn(omObjData *obj);
FbNode *Hu3DModelObjGroupGet(s16, char *);
void Hu3DModelObjTexScrollSet(s16, f32, f32, u16, s32, s32, s32);
void HuTexSizeGet(void *, void *);
void fridgedBridges_FishCreate(void);
void fridgedBridges_SeaScroll(omObjData *obj);
void fridgedBridges_GameInit(omObjData *obj);
void HmfLightStatSet(s32, s32, s32);
void omCameraViewAddMulti(s32);
void Hu3DGridDrawView(void *, struct HmfModel *);
void Hu3DGridHitListInit(void *, s32);
void CharVoiceInit(void);
void omMakeGroup(s32, s32);
void MgFlowInit(void *);
void fridgedBridges_CourseCreate(omObjData *obj);
void fridgedBridges_PathsCreate(void);
void fridgedBridges_BridgesCreate(omObjData *obj);
void fridgedBridges_SplashPoolCreate(void);
void fridgedBridges_CameraUpdate(omObjData *obj);
void omSetStat(omObjData *, s32);
void fridgedBridges_Player1Create(omObjData *obj);
void fridgedBridges_Player2Create(omObjData *obj);
void fridgedBridges_Player3Create(omObjData *obj);
void fridgedBridges_Player4Create(omObjData *obj);
void fridgedBridges_PlayerBob(omObjData *obj);
void fridgedBridges_PlayerFreeze(omObjData *obj);
void fridgedBridges_LedgeClear(omObjData *obj);
void fridgedBridges_RescueCreate(omObjData *obj);
void fridgedBridges_FishPush(omObjData *obj);
void fridgedBridges_RespawnPosSet(omObjData *obj);
void fridgedBridges_Intro(omObjData *obj);
void fridgedBridges_Result(omObjData *obj);
s32 fridgedBridges_NoneFallingCheck(void);
void fridgedBridges_FishUpdate(omObjData *obj);
void fridgedBridges_PathNearestGet(FridgedPlayerData *data, FridgedCamPos *nearest, FridgedCamPos *second);
void *HuMemAllocTag(s32, s16);
void fridgedBridges_RescueUpdate(omObjData *obj);
f32 HuFaceHeightGet(f32, f32, f32, MinigameVtx16 *, u16 *);
void Hu3DGridHitCheck(s16, u8 *, void *, Vec *);
u16 *Hu3DGridHitListNext(u8 *);
void fridgedBridges_PointInFaceCallback(s32 model, s32 indices, s32 verts, s32 pos);
void fridgedBridges_BridgeSink(omObjData *obj);
void fridgedBridges_BridgeSinkWait(omObjData *obj);
s16 fridgedBridges_CpuPathSelect(omObjData *obj);
s16 HuSprAnimDataLoad(s32);
void fridgedBridges_CameraFollowCreate(omObjData *obj);
void fridgedBridges_WinnerTurn(omObjData *obj);
void fridgedBridges_LoserPose(omObjData *obj);
s32 MgFlowStateGet();
void fridgedBridges_PlayerFall(omObjData *obj);
void fridgedBridges_CpuStickGet(omObjData *obj, s8 *stickX, s8 *stickY);
void fridgedBridges_PiecePickup(omObjData *obj);
s32 fridgedBridges_GroundCheck(omObjData *obj, FridgedHit *hit);
u16 fridgedBridges_PieceTouchCheck(omObjData *obj, f32 x, f32 y, f32 z);
void fridgedBridges_FishPush(omObjData *obj);
void fridgedBridges_PieceGrow(omObjData *obj);
s32 fridgedBridges_CameraPan(f32 speed);
f32 HuTriSideXZ(f32, f32, MinigameVtx16 *, MinigameVtx16 *);
void fridgedBridges_CameraFollow(omObjData *obj);
void HmfLightLocalExec(s32);
s32 HuPointInTriXZ(f32, f32, FridgedVec3s *);
void Hu3DObjQueue(FridgedDrawModel *, s16, Mtx *, f32 (*)[4]);
void fridgedBridges_GridPartAdd(u16 index, FridgedDrawSet *set, FridgedDrawModel *src, u16 part);
void Hu3DMtxRotApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxScaleApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxCat(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void func_8007DE20_main(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void fridgedBridges_OverlayMain(void);
void fridgedBridges_PiecePlace(omObjData *obj);
void fridgedBridges_PieceShrink(omObjData *obj);
void fridgedBridges_CameraPanInit(void);
void fridgedBridges_Exit(void);
void fridgedBridges_SplashUpdate(omObjData *obj);
void fridgedBridges_ModelMtxSet(HmfModel *model, f32 (*mf)[4]);
void fridgedBridges_GridDraw(FridgedDrawSet *set, HmfModel *model);

#endif
