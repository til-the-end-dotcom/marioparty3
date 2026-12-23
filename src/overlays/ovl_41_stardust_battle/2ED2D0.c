#include "common.h"
#include "stardustBattle.h"

typedef struct {
    /* 0x00 */ char unk00[0x18];
    /* 0x18 */ Vec trans;
    /* 0x24 */ char unk24[0x28];
    /* 0x4C */ s32 state;
    /* 0x50 */ s32 timer;
} StardustRaysObjView;

extern StardustRaysObjView *stardustBattle_RaysObj;

extern f32 D_800EB744_minigame;
extern f32 D_800EB748_minigame;
extern f32 D_800EB774_minigame;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} RGBA;
extern u8 D_800D2008_main;

typedef struct StardustTimer {
    /* 0x00 */ s16 active;
    /* 0x02 */ s16 group;
    /* 0x04 */ s16 anim;
    /* 0x06 */ s16 animTimer;
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 scale;
} StardustTimer; // sizeof 0x14
extern StardustTimer *stardustBattle_Timers;

typedef struct StardustPoint {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
    /* 0x06 */ s16 count;
    /* 0x08 */ s16 vtx[8];
    /* 0x18 */ u8 fixed;
    /* 0x1C */ Vec normal;
    /* 0x28 */ f32 height;
} StardustPoint; // sizeof 0x2C

typedef struct StardustStageWork {
    /* 0x00 */ s16 stage;
    /* 0x02 */ s16 tex0;
    /* 0x04 */ s16 tex1;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ f32 u0;
    /* 0x0C */ f32 v0;
    /* 0x10 */ f32 u1;
    /* 0x14 */ f32 v1;
    /* 0x18 */ f32 cometU;
    /* 0x1C */ f32 cometV;
    /* 0x20 */ s16 pointNum;
    /* 0x22 */ char unk22[2];
    /* 0x24 */ StardustPoint *points;
    /* 0x28 */ void *waves;
    /* 0x2C */ s16 cometTex;
    /* 0x2E */ char unk2E[2];
    /* 0x30 */ void (*update)(omObjData *);
    /* 0x34 */ void (*cleanup)(omObjData *);
} StardustStageWork; // sizeof 0x38
typedef struct StardustMirrorView {
    /* 0x00 */ char unk00[0x24];
    /* 0x24 */ s16 chr;
    /* 0x26 */ char unk26[0x12];
    /* 0x38 */ s16 savedMotion;
} StardustMirrorView;
typedef struct StardustPlayerView {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 resultMotion;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 frame;
    /* 0x0C */ char unk_0C[6];
    /* 0x12 */ s16 modelSwapped;
    /* 0x14 */ char unk_14[4];
    /* 0x18 */ s32 winMotion;
    /* 0x1C */ s32 loseMotion;
    /* 0x20 */ s16 playerNo;
    /* 0x22 */ s16 pad;
    /* 0x24 */ StardustPoint *unk_24;
    /* 0x28 */ void *unk_28;
    /* 0x2C */ char unk_2C[4];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ char unk_38[1];
    /* 0x39 */ u8 savedMotionLow;
    /* 0x3A */ s16 entranceStep;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ char unk_40[8];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ char unk_4C[0x20];
    /* 0x6C */ void (*extraFunc)(omObjData *);
    /* 0x70 */ void (*inputFunc)(omObjData *);
    /* 0x74 */ void (*moveFunc)(omObjData *);
    /* 0x78 */ void (*exitFunc)(omObjData *);
} StardustPlayerView;
extern omObjData *stardustBattle_BossObj;
StardustPlayerView *stardustBattle_ObjGetData(omObjData *obj);

void stardustBattle_BossMotionPlay(s32 motion, s32 start, s32 end, s32 attr);

void stardustBattle_WavesFree(void *obj);

f32 stardustBattle_AngleStep(f32, f32, f32);

extern u16 D_800EC280_minigame;
extern omObjData *D_800EC598_minigame[];
void stardustBattle_CameraFollowPlayer(omObjData *obj);

extern u16 D_800EC280_minigame;
extern omObjData *D_800EC598_minigame[];
void stardustBattle_PlayerResultMotion(omObjData *obj);

void stardustBattle_PlayerEntrance(omObjData *obj);

typedef struct StardustRayOnView {
    /* 0x00 */ s16 on;
    /* 0x02 */ char unk02[0x26];
} StardustRayOnView;
extern StardustRayOnView *stardustBattle_Rays;

typedef union StardustWorkPtr {
    struct {
        u32 b0 : 8;
        u32 b1 : 8;
        u32 b2 : 8;
        u32 b3 : 8;
    } bytes;
    StardustPlayerView *ptr;
} StardustWorkPtr;

extern u16 D_800EBE28_minigame;
extern omObjData *D_800EC1C0_minigame[];

void MgFloorTiltScaleSet(omObjData *, f32);
void MgFloorSlowdownSet(omObjData *, f32);
void MgFloorGripSet(omObjData *, f32);

typedef struct StardustStar {
    /* 0x00 */ s16 active;
    /* 0x02 */ s16 model[2];
    /* 0x06 */ s16 shadow[2];
    /* 0x0a */ s16 shadowModel;
    /* 0x0c */ s16 glowModel;
    /* 0x0e */ s16 unk0E;
    /* 0x10 */ s16 curModel;
    /* 0x12 */ s16 bounces;
    /* 0x14 */ s16 timer;
    /* 0x16 */ s16 state;
    /* 0x18 */ s16 falling;
    /* 0x1a */ s16 unk1A;
    /* 0x1c */ Vec prev;
    /* 0x28 */ Vec pos;
    /* 0x34 */ Vec rot;
    /* 0x40 */ Vec vel;
    /* 0x4c */ Vec target;
    /* 0x58 */ Vec grabPos;
    /* 0x64 */ f32 heading;
    /* 0x68 */ f32 glow;
    /* 0x6c */ f32 prevGlow;
    /* 0x70 */ f32 pitch;
    /* 0x74 */ f32 yaw;
    /* 0x78 */ f32 roll;
} StardustStar; // sizeof 0x7C
typedef struct StardustStarList {
    /* 0x00 */ s16 starModel;
    /* 0x02 */ s16 blinkModel;
    /* 0x04 */ s16 shadowModel;
    /* 0x06 */ s16 glowAnim;
    /* 0x08 */ s16 count;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ StardustStar *stars;
} StardustStarList;
extern StardustStarList *stardustBattle_Stars;

typedef struct StardustWaveSlotView {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 id;
    /* 0x02 */ char unk02[0x3A];
} StardustWaveSlotView; // sizeof 0x3C

typedef struct StardustSlot {
    /* 0x00 */ s16 used;
    /* 0x02 */ s16 aimed;
    /* 0x04 */ Vec pos;
} StardustSlot; // sizeof 0x10

typedef struct StardustStarSlots {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 capacity;
    /* 0x04 */ s16 aimedNum;
    /* 0x08 */ StardustSlot *slots;
} StardustStarSlots; // sizeof 0xC
extern StardustStarSlots *stardustBattle_StarSlots;
void stardustBattle_StarSlotsShuffle(s32, s32);

void stardustBattle_MainUpdate(omObjData *);
void stardustBattle_StageCreate(void);
void stardustBattle_SparksCreate(void);
void stardustBattle_HitFxCreate(void);
void stardustBattle_PlayerAdd(void);
void stardustBattle_PlayerCreate(omObjData *);
void Hu3DModelFaceReverse(s16);
void Hu3DMtxScaleApply(f32 *, f32, f32, f32);
extern s32 D_800A178C_main[][6];
extern Vec stardustBattle_PlayerStartPos[];
extern s32 stardustBattle_PlayerNoTbl[];

typedef struct StardustPlayerAddView {
    /* 0x00 */ s16 startNo;
    /* 0x02 */ char unk02[0x1E];
    /* 0x20 */ s16 player;
    /* 0x22 */ char unk22[0xA];
    /* 0x2C */ Vec pos;
    /* 0x38 */ char unk38[2];
    /* 0x3A */ s16 clearState[0x10];
    /* 0x5A */ char unk5A[0x12];
    /* 0x6C */ void (*func[4])(omObjData *);
} StardustPlayerAddView; // sizeof 0x7C

typedef struct StardustWave {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 id;
    /* 0x04 */ Vec pos;
    /* 0x10 */ f32 radius;
    /* 0x14 */ f32 height;
    /* 0x18 */ f32 speed;
    /* 0x1C */ f32 width;
    /* 0x20 */ f32 scale;
    /* 0x24 */ f32 curHeight;
    /* 0x28 */ f32 outerSq;
    /* 0x2C */ f32 innerSq;
    /* 0x30 */ f32 dist;
    /* 0x34 */ f32 curWidth;
    /* 0x38 */ f32 invWidth;
} StardustWave; // sizeof 0x3C
void stardustBattle_BossCreate(void);
void stardustBattle_StarsCreate(void);
void stardustBattle_CameraInit(void);
void stardustBattle_TimerCreate(void);
s16 HuParticleBurstCreate(s32, s32);
extern s16 stardustBattle_PuffFxNo;
extern s32 stardustBattle_Flag10Set;

extern u8 D_800D1FF0_main;
extern void *HuMemAllocTag(s32 size, s16 tag);

s32 stardustBattle_SprModelGfxBuild(HuSprite_Unk84_Struct *spr, HmfData *hmf, f32 scale, u16 x, u16 y);
extern Gfx stardustBattle_SprModelSetupDl[];
extern s16 D_800CDD6A_main;
extern HmfModel *HmfModelData;

typedef struct StardustBossMoveView {
    /* 0x00 */ s16 timer;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 state;
    /* 0x06 */ char unk_06[0x1E];
    /* 0x24 */ s16 riseTimer;
    /* 0x26 */ char unk_26[2];
    /* 0x28 */ f32 stepX;
    /* 0x2C */ f32 stepY;
    /* 0x30 */ f32 stepZ;
    /* 0x34 */ char unk_34[4];
    /* 0x38 */ s16 unk_38;
} StardustBossMoveView;

typedef struct StardustBossBurstView {
    /* 0x00 */ s16 timer;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 state;
    /* 0x06 */ char unk_06[0x12];
    /* 0x18 */ s32 spinSpeed;
    /* 0x1C */ char unk_1C[0x30];
    /* 0x4C */ Vec burstPos;
} StardustBossBurstView;

s16 Hu3DObjIndexGet(HmfData *, char *);
void stardustBattle_MirrorStageUpdate(omObjData *obj);

void stardustBattle_TexScroll(s16, f32, f32, s32, s32, s32);
extern u8 D_800D6A90_main;

s16 stardustBattle_BossStateGet(void);
void stardustBattle_BossBurstStart(void);
void stardustBattle_PlayerFaceBoss(f32 speed);
extern void (*stardustBattle_StageEnterTbl[])(omObjData *);
extern void (*stardustBattle_StageInputTbl[])(omObjData *);
extern void (*stardustBattle_StageMoveTbl[])(omObjData *);
extern void (*stardustBattle_StageExitTbl[])(omObjData *);
extern s32 stardustBattle_StateFrame;
extern s32 stardustBattle_State;
extern s32 stardustBattle_StateStep;

extern s32 stardustBattle_ExitTimer;
extern s16 stardustBattle_ExitFadeTime;

typedef struct StardustStarModelsView {
    s16 active;
    s16 model[6];
    char pad0E[0x1A];
    Vec pos;
    Vec rot;
    f32 velX;
} StardustStarModelsView;

extern s16 *stardustBattle_Player;
void stardustBattle_BossNodStart(void);

s16 HuParticleBurstStart(s16, f32, f32, f32);
void stardustBattle_StarRemove(s16 index);

extern StardustStageWork *stardustBattle_StageWork;
void stardustBattle_StageInit(omObjData *);
void MgStageObjSet(u8);

extern s32 D_80114AAC_stardust_battle;

void stardustBattle_CameraMoveUpdate(omObjData *);
void stardustBattle_CameraSave(s32);
extern s32 stardustBattle_CamMoveTimer;
extern s32 stardustBattle_CamMoveFrames;
extern s32 stardustBattle_CamMoving;
extern s32 stardustBattle_CamEaseType;

typedef struct StardustBossFlyView {
    /* 0x00 */ s16 timer;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 state;
    /* 0x06 */ char unk_06[0x1E];
    /* 0x24 */ s16 riseTimer;
    /* 0x26 */ s16 flyTime;
    /* 0x28 */ char unk_28[0xC];
    /* 0x34 */ Vec target;
    /* 0x40 */ Vec flyStart;
} StardustBossFlyView;


typedef struct StardustMirrorCharaView {
    /* 0x00 */ char unk00[0x3C];
    /* 0x3C */ f32 rotY;
} StardustMirrorCharaView;

void stardustBattle_SprModelFrameSet(u16 modelId, HuSprite_Unk84_Struct *spr, u16 frame, RGBA *color);
typedef struct StardustSpark {
    /* 0x00 */ u16 active;
    /* 0x02 */ s16 model;
    /* 0x04 */ RGBA color;
    /* 0x08 */ f32 frame;
    /* 0x0C */ f32 speed;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec vel;
    /* 0x28 */ Vec scale;
} StardustSpark;
typedef struct StardustSprFiles {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ s16 spark;
    /* 0x04 */ s16 flash;
    /* 0x06 */ s16 timer[2];
} StardustSprFiles;
extern StardustSpark *stardustBattle_Sparks;
extern StardustSprFiles *stardustBattle_SprFiles;

s32 stardustBattle_SpriteLoad(s32 fileNo);
s32 stardustBattle_SprModelCreate(HuSprite_Unk84_Struct *spr, RGBA *color);
s32 stardustBattle_SprModelCopy(HuSprite_Unk84_Struct *spr, u16 modelId, RGBA *color);
void stardustBattle_SparksUpdate(omObjData *obj);
extern omObjData *stardustBattle_SparkObj;
extern RGBA stardustBattle_SparkColor;

typedef struct StardustResultView {
    /* 0x00 */ char unk00[0x38];
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 rotY;
} StardustResultView;
s32 MgPlayerStateGet(omObjData *);
s32 MgPlayerMotionForce(omObjData *, u16);
f32 stardustBattle_AngleDiff(f32 a, f32 b);

typedef struct StardustMoveView {
    /* 0x00 */ char unk00[0xA];
    /* 0x0A */ s16 frame;
    /* 0x0C */ s16 moving;
    /* 0x0E */ s16 moveTime;
    /* 0x10 */ char unk10[0x12];
    /* 0x22 */ s16 pad;
    /* 0x24 */ char unk24[0xC];
    /* 0x30 */ f32 posY;
} StardustMoveView;
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];
extern s16 stardustBattle_BossRippleOn;
s32 stardustBattle_WaveStart(f32 x, f32 z, f32 height, f32 speed, f32 scale, f32 radius);

extern omObjData *stardustBattle_HitFxObj;
extern s32 stardustBattle_HitFxFileTbl[];
extern s32 stardustBattle_HitFxAttrTbl[];
void stardustBattle_HitFxUpdate(omObjData *);

s16 stardustBattle_StarLaunch(Vec *, Vec *, f32);

typedef struct StardustWaveNear {
    /* 0x00 */ f32 dist;
    /* 0x04 */ s32 index;
} StardustWaveNear;
extern StardustWaveNear stardustBattle_WaveNearList[32];

void stardustBattle_TimerUpdate(omObjData *);
void stardustBattle_TimerSet(s16, s32);
extern s16 stardustBattle_TimerXTbl[];
extern s16 stardustBattle_TimerYTbl[];
extern s32 stardustBattle_TimerFileTbl[];
extern s32 stardustBattle_PlayTime;
extern s32 stardustBattle_RecordTime;
extern s32 stardustBattle_RecordMode;
extern omObjData *stardustBattle_TimerObj;

void Hu3DMtxRotApply(f32 *, f32, f32, f32);
void stardustBattle_StarsUpdate(omObjData *);

extern s32 stardustBattle_TimerSprNoTbl[];
extern u8 stardustBattle_TimerDigits[][6];

typedef struct StardustGrabEntry {
    /* 0x00 */ s32 index;
    /* 0x04 */ f32 dist;
} StardustGrabEntry;
extern StardustGrabEntry stardustBattle_GrabList[10];
extern StardustGrabEntry stardustBattle_GrabSwap;

typedef struct StardustFlowData {
    /* 0x00 */ s8 unk00;
    /* 0x01 */ s8 unk01;
    /* 0x02 */ char unk02[0x26];
} StardustFlowData; // sizeof 0x28
extern s16 D_800EC1B8_minigame;
u16 GWMgRecordGet(s16);
void MgFlowInit(void *);
extern s16 stardustBattle_StageHpTbl9[];
extern s16 stardustBattle_StageHpTbl6[];
extern s16 stardustBattle_StageHpTbl3[];
extern const s16 stardustBattle_StartText[];
extern const s16 stardustBattle_FinishText[];
extern omObjData *stardustBattle_MainObj;
extern s32 stardustBattle_FrameCount;
extern s32 D_80114AA8_stardust_battle;
extern s32 stardustBattle_PlayTime;
extern s32 stardustBattle_RecordTime;
extern s32 stardustBattle_RecordMode;
extern s32 stardustBattle_StageChangeOn;
extern s16 stardustBattle_Result;
extern s16 stardustBattle_PlayerHit;
extern f32 stardustBattle_IdentityMtx[4][4];
typedef struct StardustBossWork {
    /* 0x00 */ s16 timer;
    /* 0x02 */ s16 rippleTimer;
    /* 0x04 */ s16 state;
    /* 0x06 */ s16 hp;
    /* 0x08 */ s16 hitStar;
    /* 0x0A */ s16 canBeHit;
    /* 0x0C */ s16 stage;
    /* 0x0E */ s16 nextStage;
    /* 0x10 */ s16 waitTime;
    /* 0x12 */ s16 dropNo;
    /* 0x14 */ s16 dropTimer;
    /* 0x16 */ s16 rayNum;
    /* 0x18 */ f32 spinSpeed;
    /* 0x1C */ f32 heading;
    /* 0x20 */ f32 knockAngle;
    /* 0x24 */ s16 riseTimer;
    /* 0x26 */ s16 flyTime;
    /* 0x28 */ Vec step;
    /* 0x34 */ Vec target;
    /* 0x40 */ Vec flyStart;
    /* 0x4C */ Vec burstPos;
    /* 0x58 */ f32 speed;
    /* 0x5C */ Vec wakePos;
    /* 0x68 */ f32 tintR;
    /* 0x6C */ f32 tintG;
    /* 0x70 */ f32 tintB;
} StardustBossWork; // sizeof 0x74
extern StardustBossWork *stardustBattle_Boss;
extern s32 stardustBattle_BossMaxHp;
extern s16 *stardustBattle_StageHpTbl;
extern StardustFlowData stardustBattle_FlowData;
s32 omCameraViewAdd(void);
void stardustBattle_MainCreate(omObjData *);

void stardustBattle_WavesUpdate(omObjData *obj);

u8 MgFlowStateGet(void);
extern f32 D_800EB770_minigame;
void MgPlayerMain(omObjData *);
s16 stardustBattle_StageGet(void);
void stardustBattle_PlayerBoundsClamp(omObjData *obj);
void stardustBattle_PlayerPushOut(omObjData *obj);
s16 stardustBattle_StarHitCheck(omObjData *, s16, Vec *);
void stardustBattle_PlayerStarUpdate(omObjData *, s16);

u8 MgFlowStateGet(void);
s16 stardustBattle_StarGrab(omObjData *obj);
StardustStar *stardustBattle_StarGet(s16 index);
void stardustBattle_StarThrow(s16 index);
void stardustBattle_StarPosSet(s16 index, f32 x, f32 y, f32 z);
void stardustBattle_StarRotSet(s16 index, f32 x, f32 y, f32 z);
f32 stardustBattle_Lerp(f32, f32, f32);
void stardustBattle_MtxLerp(f32 *from, f32 *to, f32 *out, f32 t);
void stardustBattle_ObjHookMtxGet(omObjData *obj, char *part, f32 *out);
void Hu3DMotionOverlaySet(s16, s16, s32);
void Hu3DMtxCopy(f32 (*dst)[4], f32 (*src)[4]);

extern f32 stardustBattle_CamBackEaseTbl[];
void stardustBattle_CameraApply(s32 camIndex);
f32 stardustBattle_AngleLerp(f32, f32, f32);
f32 stardustBattle_Lerp(f32, f32, f32);

void Hu3DModelExtraTexSet(s16, char *);
void stardustBattle_WavesAlloc(omObjData *obj);
void stardustBattle_WaterStageUpdate(omObjData *obj);

typedef struct StardustCamPos {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 zoom;
} StardustCamPos; // sizeof 0x1C
extern StardustCamPos stardustBattle_CamViewTbl[];
extern void (*stardustBattle_EndingFunc)(omObjData *);
extern s16 stardustBattle_AmbientSfxNo;
void stardustBattle_CameraMoveTo(f32, f32, f32, f32, f32, f32, f32, s32);
void MgFlowStateSet(u8);
void stardustBattle_ExitOverlay(void);
void stardustBattle_ExitCheck(omObjData *obj);
void stardustBattle_RecordWinUpdate(omObjData *);
void stardustBattle_RecordLoseUpdate(omObjData *);
void stardustBattle_WinUpdate(omObjData *);
void stardustBattle_LoseUpdate(omObjData *);
s16 stardustBattle_PlayerModelSwap(s16);
s16 stardustBattle_PlayerEntranceStart(void);
s16 stardustBattle_PlayerEntranceDone(void);
f32 stardustBattle_BossMotionSpeedGet(void);
f32 stardustBattle_BossMotionTimeGet(void);
void stardustBattle_BossMotionTimeSet(f32);
void stardustBattle_BossMotionSpeedSet(f32);
void stardustBattle_BossHeightSet(f32, s16);
void stardustBattle_CameraFollowStart(void);
void stardustBattle_TimerSlideOut(s16);
void stardustBattle_BossStopStart(void);
void stardustBattle_StarsClear(void);
void stardustBattle_PlayerExtraClear(void);
void stardustBattle_PlayerResultStart(void);
void stardustBattle_BossFlyStart(void);

// Overlay entry point: set up the object manager, camera, lights and the game's settings.
void stardustBattle_OvlEntry(void) {
    u8 cam;

    Hu3DAnimInit(50);
    omInitObjMan(50, 10);
    omSysObjInit();
    HmfSprInit(0x40);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    HmfLightColorSet(0, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, -56.0f, 50.0f, 56.0f);
    omCameraInit(1);
    cam = omCameraViewAdd();
    ScissorSet(cam, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cam, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 4000.0f);
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    D_800EC1B8_minigame = 0;
    stardustBattle_PlayTime = 0;
    stardustBattle_StateFrame = 0;
    stardustBattle_FrameCount = 0;
    D_80114AA8_stardust_battle = 0;
    D_80114AAC_stardust_battle = 0;
    stardustBattle_State = -1;
    stardustBattle_StateStep = 0;
    stardustBattle_RecordMode = 0;
    stardustBattle_BossRippleOn = 1;
    stardustBattle_BossMaxHp = 9;
    stardustBattle_StageHpTbl = stardustBattle_StageHpTbl9;
    stardustBattle_StageChangeOn = 1;
    stardustBattle_RecordMode = _CheckFlag(0x1C);
    if (stardustBattle_RecordMode != 0) {
        stardustBattle_RecordMode = 1;
        stardustBattle_RecordTime = GWMgRecordGet(9);
        if (stardustBattle_RecordTime == 0) {
            stardustBattle_RecordTime = 4500;
        }
    }
    switch ((GwSystem.playMode & 4) && _CheckFlag(0x1C) == 0 ? GwStory.unk2 : 2) {
        case 0:
            stardustBattle_BossMaxHp = 3;
            stardustBattle_StageHpTbl = stardustBattle_StageHpTbl3;
            break;
        case 1:
            stardustBattle_BossMaxHp = 6;
            stardustBattle_StageHpTbl = stardustBattle_StageHpTbl6;
            break;
        default:
            stardustBattle_BossMaxHp = 9;
            stardustBattle_StageHpTbl = stardustBattle_StageHpTbl9;
            break;
    }
    stardustBattle_Result = -1;
    stardustBattle_PlayerHit = 0;
    stardustBattle_SprFiles = HuMemAllocTag(0x40, 0x7918);
    stardustBattle_Player = NULL;
    stardustBattle_StageWork = NULL;
    stardustBattle_BossObj = NULL;
    stardustBattle_Boss = NULL;
    stardustBattle_Stars = NULL;
    stardustBattle_RaysObj = NULL;
    stardustBattle_Rays = NULL;
    guMtxIdentF(stardustBattle_IdentityMtx);
    stardustBattle_MainObj = omAddObj(0x20, 0, 0, -1, stardustBattle_MainCreate);
    memset(&stardustBattle_FlowData, 0, sizeof(StardustFlowData));
    stardustBattle_FlowData.unk01 = 4;
    MgFlowInit(&stardustBattle_FlowData);
    GMesPreload(stardustBattle_StartText, 1);
    GMesPreload(stardustBattle_FinishText, 1);
}

// Set up every part of the game.
void stardustBattle_MainCreate(omObjData *obj) {
    obj->func = stardustBattle_MainUpdate;
    stardustBattle_StageCreate();
    stardustBattle_SparksCreate();
    stardustBattle_HitFxCreate();
    stardustBattle_PlayerAdd();
    stardustBattle_BossCreate();
    stardustBattle_StarsCreate();
    stardustBattle_CameraInit();
    stardustBattle_TimerCreate();
    stardustBattle_PuffFxNo = HuParticleBurstCreate(0x1CA9, 10);
    if (_CheckFlag(10)) {
        stardustBattle_Flag10Set = 1;
    }
}

const s16 stardustBattle_StartText[] = { -32142, -32141, -32160, -32143, -32141, 0 };

const s16 stardustBattle_FinishText[] = { -32155, -32152, -32147, -32152, -32142, -32153, 0, 0, 0, 0 };

// The game's sequence: entrances, play, how it ended and the fade out.
void stardustBattle_MainUpdate(omObjData *obj) {
    StardustBossWork *ship = stardustBattle_Boss;
    s32 sec;

    switch (stardustBattle_State) {
        case -1:
            if (stardustBattle_StateFrame > 0) {
                stardustBattle_CamEaseType = 0;
                stardustBattle_CameraMoveTo(stardustBattle_CamViewTbl[0].pos.x, stardustBattle_CamViewTbl[0].pos.y,
                                              stardustBattle_CamViewTbl[0].pos.z, stardustBattle_CamViewTbl[0].rot.x,
                                              stardustBattle_CamViewTbl[0].rot.y, stardustBattle_CamViewTbl[0].rot.z,
                                              stardustBattle_CamViewTbl[0].zoom, 1);
                stardustBattle_AmbientSfxNo = HuAudFXPlay(0x50C);
                WipeCreateIn(0xFF, 0x10);
                stardustBattle_StateFrame = 0;
                stardustBattle_State++;
            }
            break;
        case 0:
            if (WipeStatGet() == 0 && stardustBattle_PlayerEntranceStart() != 0) {
                stardustBattle_StateFrame = 0;
                stardustBattle_State++;
            }
            break;
        case 1:
            if (stardustBattle_PlayerEntranceDone() != 0) {
                stardustBattle_CamEaseType = 0;
                stardustBattle_CameraMoveTo(stardustBattle_CamViewTbl[1].pos.x, stardustBattle_CamViewTbl[1].pos.y,
                                              stardustBattle_CamViewTbl[1].pos.z, stardustBattle_CamViewTbl[1].rot.x,
                                              stardustBattle_CamViewTbl[1].rot.y, stardustBattle_CamViewTbl[1].rot.z,
                                              stardustBattle_CamViewTbl[1].zoom, 0x25);
                stardustBattle_StateFrame = 0;
                stardustBattle_State++;
            }
            break;
        case 2:
            if (stardustBattle_CamMoving == 0) {
                HuAudSeqPlay(0x41);
                stardustBattle_StateFrame = 0;
                stardustBattle_State++;
            }
            break;
        case 3:
            if (stardustBattle_StateFrame >= 22.5) {
                stardustBattle_CamEaseType = 3;
                stardustBattle_CameraMoveTo(stardustBattle_CamViewTbl[2].pos.x, stardustBattle_CamViewTbl[2].pos.y,
                                              stardustBattle_CamViewTbl[2].pos.z, stardustBattle_CamViewTbl[2].rot.x,
                                              stardustBattle_CamViewTbl[2].rot.y, stardustBattle_CamViewTbl[2].rot.z,
                                              stardustBattle_CamViewTbl[2].zoom, 0xF);
                stardustBattle_PlayerModelSwap(0);
                stardustBattle_StateFrame = 0;
                stardustBattle_State++;
            }
            break;
        case 4:
            if (stardustBattle_CamMoving == 0) {
                stardustBattle_BossMotionPlay(0, 0, 300, 0);
                HuAudFXPlay(0x511);
                stardustBattle_StateFrame = 0;
                stardustBattle_State++;
            }
            break;
        case 5:
            if (stardustBattle_BossMotionTimeGet() >= 60.0f && stardustBattle_BossMotionSpeedGet() == 1.0f) {
                stardustBattle_BossMotionTimeSet(60.0f);
                stardustBattle_BossMotionSpeedSet(0.0f);
            }
            if (stardustBattle_StateFrame == 43.0f) {
                stardustBattle_BossHeightSet(450.0f, 0x1E);
            }
            if (stardustBattle_StateFrame > 45.0f) {
                stardustBattle_BossMotionPlay(0, 60, 0, 4);
                stardustBattle_BossMotionSpeedSet(2.0f);
                stardustBattle_CamEaseType = 2;
                stardustBattle_CameraMoveTo(stardustBattle_CamViewTbl[4].pos.x, stardustBattle_CamViewTbl[4].pos.y,
                                              stardustBattle_CamViewTbl[4].pos.z, stardustBattle_CamViewTbl[4].rot.x,
                                              stardustBattle_CamViewTbl[4].rot.y, stardustBattle_CamViewTbl[4].rot.z,
                                              stardustBattle_CamViewTbl[4].zoom, 0x16);
                if (stardustBattle_AmbientSfxNo != -1) {
                    HuAudFXFadeOut(stardustBattle_AmbientSfxNo, 0x16);
                    stardustBattle_AmbientSfxNo = -1;
                }
                stardustBattle_StateFrame = 0;
                stardustBattle_State++;
            }
            break;
        case 6:
            if (stardustBattle_CamMoving == 0) {
                GMesCreate(9);
                HuAudFXPlay(0xE);
                stardustBattle_CameraFollowStart();
                stardustBattle_State++;
            }
            break;
        case 7:
            if (GMesStatGet() == 0) {
                stardustBattle_TimerSet(0, stardustBattle_PlayTime);
                MgFlowStateSet(2);
                stardustBattle_State++;
            }
            break;
        case 8:
            stardustBattle_PlayTime++;
            stardustBattle_TimerSet(0, stardustBattle_PlayTime);
            if (stardustBattle_PlayTime == 4470) {
                stardustBattle_TimerSlideOut(0);
                stardustBattle_TimerSlideOut(1);
            } else if (stardustBattle_PlayTime == 4499) {
                GMesCreate(0x1A, 0x1F, 0x9C, 0x20);
            } else if (stardustBattle_PlayTime >= 4500) {
                sec = 5400 - stardustBattle_PlayTime + 29;
                GMesTimerValueSet(sec / 30);
            }
            if (stardustBattle_PlayTime >= 5400 || stardustBattle_PlayerHit != 0 || ship->hp <= 0) {
                GMesTimerEnd();
                GMesCreate(0x14);
                MgFlowStateSet(3);
                stardustBattle_BossStopStart();
                stardustBattle_StarsClear();
                HuAudSeqFadeOut(0x78);
                stardustBattle_PlayerExtraClear();
                if (ship->hp <= 0) {
                    stardustBattle_Result = 0;
                    sec = (5400 - stardustBattle_PlayTime + 29) / 30;
                    if (sec >= 60) {
                        GwPlayer[((StardustPlayerAddView *)stardustBattle_Player)->player].bonusCoin = 3;
                    } else if (sec >= 40) {
                        GwPlayer[((StardustPlayerAddView *)stardustBattle_Player)->player].bonusCoin = 2;
                    } else if (sec >= 20) {
                        GwPlayer[((StardustPlayerAddView *)stardustBattle_Player)->player].bonusCoin = 1;
                    } else {
                        GwPlayer[((StardustPlayerAddView *)stardustBattle_Player)->player].bonusCoin = 0;
                    }
                } else {
                    GwPlayer[((StardustPlayerAddView *)stardustBattle_Player)->player].bonusCoin = -1;
                }
                stardustBattle_StateFrame = 0;
                stardustBattle_State++;
            }
            break;
        case 9:
            if (GMesStatGet() == 0 && (stardustBattle_BossStateGet() == 12 ||
                                       (stardustBattle_RecordMode != 0 && stardustBattle_Result >= 0 &&
                                        stardustBattle_PlayTime < stardustBattle_RecordTime))) {
                MgFlowStateSet(4);
                stardustBattle_PlayerResultStart();
                stardustBattle_StateStep = 0;
                if (stardustBattle_RecordMode == 0 || stardustBattle_Result < 0 ||
                    stardustBattle_PlayTime >= stardustBattle_RecordTime) {
                    stardustBattle_BossFlyStart();
                }
                if (stardustBattle_RecordMode != 0) {
                    if (stardustBattle_Result >= 0) {
                        stardustBattle_EndingFunc = stardustBattle_RecordWinUpdate;
                    } else {
                        stardustBattle_EndingFunc = stardustBattle_RecordLoseUpdate;
                    }
                } else if (stardustBattle_Result >= 0) {
                    stardustBattle_EndingFunc = stardustBattle_WinUpdate;
                } else {
                    stardustBattle_EndingFunc = stardustBattle_LoseUpdate;
                }
                stardustBattle_State++;
                stardustBattle_StateFrame = 0;
            }
            break;
        case 10:
            if (stardustBattle_EndingFunc != NULL) {
                stardustBattle_EndingFunc(obj);
            }
            break;
        case 32:
        case 64:
            WipeColorSet(0xFF, 0xFF, 0xFF);
            WipeCreateOut(0xB, 0x10);
            HuAudSeqFadeOut(0x10);
            HuAudFXFadeOutAll(0x10);
            HuAudFXPlay(0x509);
            stardustBattle_State = 99;
            stardustBattle_StateFrame = 0;
            break;
        case 99:
            if (WipeStatGet() == 0) {
                obj->func = (void *)stardustBattle_ExitOverlay;
            }
            break;
    }
    stardustBattle_ExitCheck(obj);
    stardustBattle_FrameCount++;
    stardustBattle_StateFrame++;
}

// Stop sounds and leave the overlay.
void stardustBattle_ExitOverlay(void) {
    HuAudSeqStop();
    omOvlReturnEx(1);
}

// Fade out and leave when D_800D530C_main is 1.
void stardustBattle_ExitCheck(omObjData *obj) {
    if (stardustBattle_ExitTimer != 0) {
        if (stardustBattle_ExitTimer == 1) {
            obj->func = (void *)stardustBattle_ExitOverlay;
        }
        stardustBattle_ExitTimer--;
        return;
    }
    if (D_800D530C_main == 1 && WipeStatGet() == 0) {
        s16 *time;

        stardustBattle_ExitTimer = 16;
        WipeColorSet(0, 0, 0);
        time = &stardustBattle_ExitFadeTime;
        WipeCreateOut(0, *time);
        HuAudSeqFadeOut(*time);
        HuAudFXFadeOutAll(*time);
    }
}

extern u8 stardustBattle_BossExitStep;
void stardustBattle_BossFlyStart(void);
void stardustBattle_TimerPop(s16 index);

// After a record win: fly the boss forward, then start its burst.
static inline void stardustBattle_BossExitUpdate(void) {
    if (stardustBattle_BossExitStep == 2) {
        if (stardustBattle_BossStateGet() == 12) {
            stardustBattle_BossFlyStart();
            stardustBattle_BossExitStep = 1;
        }
    } else if (stardustBattle_BossExitStep == 1) {
        if (stardustBattle_BossStateGet() == 14) {
            stardustBattle_BossBurstStart();
            stardustBattle_BossExitStep = 0;
        }
    }
}

// Ending after a win in record mode: save a new record time.
void stardustBattle_RecordWinUpdate(omObjData *obj) {
    switch (stardustBattle_StateStep) {
        case 0:
            if (stardustBattle_PlayTime < stardustBattle_RecordTime) {
                stardustBattle_StateStep = 2;
            } else if (stardustBattle_BossStateGet() == 14) {
                stardustBattle_BossBurstStart();
                stardustBattle_StateStep = 16;
                stardustBattle_StateFrame = 0;
            }
            break;
        case 2:
            stardustBattle_BossExitUpdate();
            if (stardustBattle_StateFrame > 15.0f) {
                stardustBattle_RecordTime = stardustBattle_PlayTime;
                ((void (*)(s16, u16))GWMgRecordSet)(9, stardustBattle_RecordTime);
                stardustBattle_TimerSet(0, stardustBattle_PlayTime);
                stardustBattle_TimerSet(1, stardustBattle_RecordTime);
                stardustBattle_TimerPop(1);
                GMesCreate(0x1B);
                D_80114AAC_stardust_battle = 0x63;
                stardustBattle_StateStep++;
            }
            break;
        case 3:
            stardustBattle_BossExitUpdate();
            if (GMesStatGet() == 0) {
                stardustBattle_StateFrame = 0;
                stardustBattle_StateStep++;
            }
            break;
        case 4:
            stardustBattle_BossExitUpdate();
            if (stardustBattle_StateFrame >= 15) {
                HuAudSeqPlay(0x6A);
                stardustBattle_Player[2] = 13;
                GMesCreate(0x16, stardustBattle_Player[18]);
                stardustBattle_StateFrame = 0;
                stardustBattle_StateStep++;
            }
            break;
        case 5:
            if (GMesStatGet() == 0) {
                stardustBattle_StateFrame = 0;
                stardustBattle_StateStep++;
            }
            break;
        case 16:
            if (stardustBattle_StateFrame > 60.0f) {
                stardustBattle_Player[2] = 13;
                GMesCreate(0x16, stardustBattle_Player[18]);
                HuAudSeqPlay(0x65);
                D_80114AAC_stardust_battle = 0x62;
                stardustBattle_StateStep++;
            }
            break;
        case 17:
            if (GMesStatGet() == 0) {
                stardustBattle_StateFrame = 0;
                stardustBattle_StateStep++;
            }
            break;
        case 6:
        case 18:
            if (stardustBattle_StateFrame >= 15) {
                stardustBattle_State = 0x20;
                stardustBattle_StateFrame = 0;
                stardustBattle_StateStep++;
            }
            break;
    }
}

// Ending after a loss in record mode.
void stardustBattle_RecordLoseUpdate(omObjData *obj) {
    switch (stardustBattle_StateStep) {
        case 0:
            if (stardustBattle_BossStateGet() == 14) {
                stardustBattle_Player[2] = 14;
                stardustBattle_BossNodStart();
                stardustBattle_StateFrame = 0;
                stardustBattle_StateStep++;
            }
            break;
        case 1:
            if (stardustBattle_StateFrame >= 15.0f) {
                GMesCreate(0x1D);
                HuAudSeqPlay(0x6B);
                D_80114AAC_stardust_battle = 0x84;
                stardustBattle_StateFrame = 0;
                stardustBattle_StateStep++;
            }
            break;
        case 2:
            if (GMesStatGet() == 0) {
                stardustBattle_StateFrame = 0;
                stardustBattle_StateStep++;
            }
            break;
        case 3:
            if (stardustBattle_StateFrame >= 15) {
                stardustBattle_State = 0x20;
                stardustBattle_StateFrame = 0;
                stardustBattle_StateStep++;
            }
            break;
    }
}

// Ending after a win.
void stardustBattle_WinUpdate(omObjData *obj) {
    switch (stardustBattle_StateStep) {
        case 0:
            stardustBattle_PlayerFaceBoss(5.0f);
            if (stardustBattle_BossStateGet() == 14) {
                stardustBattle_BossBurstStart();
                stardustBattle_StateFrame = 0;
                stardustBattle_StateStep++;
            }
            break;
        case 1:
            stardustBattle_PlayerFaceBoss(5.0f);
            if (stardustBattle_StateFrame >= 150.0f) {
                stardustBattle_State = 0x40;
                stardustBattle_StateFrame = 0;
                stardustBattle_StateStep++;
            }
            break;
    }
}

// Ending after a loss.
void stardustBattle_LoseUpdate(omObjData *obj) {
    switch (stardustBattle_StateStep) {
        case 0:
            stardustBattle_Player[2] = 14;
            stardustBattle_StateFrame = 0;
            stardustBattle_StateStep++;
            break;
        case 1:
            if (stardustBattle_BossStateGet() == 14) {
                stardustBattle_BossNodStart();
                stardustBattle_StateFrame = 0;
                stardustBattle_StateStep++;
            }
            break;
        case 2:
            if (stardustBattle_StateFrame >= 30.0f) {
                stardustBattle_State = 0x40;
                stardustBattle_StateFrame = 0;
                stardustBattle_StateStep++;
            }
            break;
    }
}

// Allocate the lone player's data and add their object.
void stardustBattle_PlayerAdd(void) {
    StardustPlayerAddView *work;
    omObjData *obj;
    s16 i;

    work = (StardustPlayerAddView *)(stardustBattle_Player = HuMemAllocTag(sizeof(StardustPlayerAddView), 0x7918));
    MgShadowTypeSet(0);
    MgPhysicsInit();
    for (i = 0; i < 4; i++) {
        if (GwPlayer[stardustBattle_PlayerNoTbl[i]].group == 0) {
            break;
        }
    }
    i = i < 4 ? i : 0;
    work->startNo = i;
    work->player = stardustBattle_PlayerNoTbl[i];
    obj = omAddObj(16, 11, 60, -1, stardustBattle_PlayerCreate);
    D_800EC598_minigame[D_800EC280_minigame] = obj;
    D_800EC280_minigame++;
    obj->trans.x = stardustBattle_PlayerStartPos[work->startNo].x;
    obj->trans.z = stardustBattle_PlayerStartPos[work->startNo].z;
    work->pos.x = obj->trans.x;
    work->pos.y = obj->trans.y;
    work->pos.z = obj->trans.z;
    work->func[0] = NULL;
    work->func[1] = NULL;
    work->func[2] = NULL;
    work->func[3] = NULL;
    memset(work->clearState, 0, sizeof(work->clearState));
    stardustBattle_ObjSetData(obj, (u32)work);
}

extern s32 D_800A178C_main[][6];
extern s32 D_800A1790_main[][6];
extern s32 D_800A1794_main[][6];
extern s32 stardustBattle_ChrFileTbl[];
extern s32 stardustBattle_WinMotionTbl[];
void MgPlayerHitFlagSet(omObjData *, s32, s32);
void MgPlayerMotionRegister(omObjData *, s32, s32, s32, s32);
void stardustBattle_PlayerUpdate(omObjData *);
s16 stardustBattle_PlayerModelSwap(s16 mode);

typedef struct StardustPlayerWork {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s16 resultMotion;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 frame;
    /* 0x0C */ s16 moving;
    /* 0x0E */ s16 moveTime;
    /* 0x10 */ s16 hitStar;
    /* 0x12 */ s16 modelSwapped;
    /* 0x14 */ s16 invincibleTimer;
    /* 0x16 */ char unk16[2];
    /* 0x18 */ s32 winMotion;
    /* 0x1C */ s32 loseMotion;
    /* 0x20 */ s16 player;
    /* 0x22 */ s16 pad;
    /* 0x24 */ s16 chr;
    /* 0x26 */ s16 isCom;
    /* 0x28 */ s16 difficulty;
    /* 0x2A */ char unk2A[2];
    /* 0x2C */ Vec pos;
    /* 0x38 */ char unk38[0x2E];
    /* 0x66 */ s16 heldStar;
    /* 0x68 */ s16 carryAnimOn;
    /* 0x6A */ s16 grabFrame;
    /* 0x6C */ void (*func[4])(omObjData *);
} StardustPlayerWork;

typedef struct StardustCharaWork {
    /* 0x00 */ char unk00[0x34];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 rotY;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ char unk44[4];
    /* 0x48 */ f32 radius;
    /* 0x4C */ char unk4C[4];
    /* 0x50 */ u16 flags;
    /* 0x52 */ char unk52[0xA];
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ char unk60[0x8C];
    /* 0xEC */ s32 unkEC;
} StardustCharaWork;

// Load the player's models and motions.
void stardustBattle_PlayerCreate(omObjData *obj) {
    StardustPlayerWork *work;
    StardustCharaWork *chara;
    s32 player;
    s16 chr;
    s32 body;
    s32 mid;
    s32 pick;
    s32 high;
    s32 pad[2];

    work = (StardustPlayerWork *)stardustBattle_ObjGetData(obj);
    player = work->player;
    chr = GwPlayer[player].chr;
    work->chr = chr;
    work->pad = GwPlayer[player].pad;
    work->isCom = GwPlayer[player].stat & 1;
    work->difficulty = GwPlayer[player].cpu_difficulty;
    body = D_800A178C_main[chr][0];
    mid = D_800A1790_main[chr][0];
    high = D_800A1794_main[chr][0];
    MgPlayerCreate(obj, body, mid, (u16)player, 0x699, 0x1699);
    chara = obj->data;
    chara->flags &= ~1;
    chara->unkEC = 0;
    obj->model[3] = ModelRead3(3, 0x1E8D);
    obj->model[4] = ModelRead3(4, 0x1E8D);
    obj->model[10] = -1;
    obj->model[9] = ModelRead3(body | high, 0x6BD);
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 1, HuCharDataIdGet(chr, 1), 1, 0);
    MgPlayerMotionRegisterData(obj, 2, HuCharDataIdGet(chr, 2), 1, 0);
    MgPlayerMotionRegisterData(obj, 6, HuCharDataIdGet(chr, 4), 1, 0x13);
    MgPlayerMotionRegisterData(obj, 0x11, HuCharDataIdGet(chr, 0xE), 1, 0xF);
    MgPlayerMotionRegisterData(obj, 0x12, HuCharDataIdGet(chr, 0xF), 2, 0);
    MgPlayerMotionRegisterData(obj, 0x15, HuCharDataIdGet(chr, 0x1F), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x14, HuCharDataIdGet(chr, 0x1D), 0, 0);
    MgPlayerMotionRegisterData(obj, 4, HuCharDataIdGet(chr, 0x1E), 1, 0);
    MgPlayerMotionRegisterData(obj, 0x20, HuCharDataIdGet(chr, 0x22), 0, 0);
    MgPlayerMotionRegisterData(obj, 9, HuCharDataIdGet(chr, 7), 1, 0x27);
    MgPlayerMotionRegister(obj, 0x21, HuCharDataIdGet(chr, 0x23), 2, 0);
    MgPlayerMotionRegisterData(obj, 0x22, HuCharDataIdGet(chr, 0x24), 2, 0);
    if (chr != 5) {
        MgPlayerMotionRegisterData(obj, 5, HuCharDataIdGet(chr, 0x8E), 0, 0);
        MgPlayerMotionRegisterData(obj, 0x26, HuCharDataIdGet(chr, 0x12), 0, 0);
        MgPlayerMotionRegisterData(obj, 0x27, HuCharDataIdGet(chr, 0x1C), 0, 0);
    } else {
        MgPlayerMotionRegisterData(obj, 5, 0xA015C, 0, 0);
        MgPlayerMotionRegisterData(obj, 0x26, 0xA015B, 0, 0);
        MgPlayerMotionRegisterData(obj, 0x27, 0xA015A, 0, 0);
    }
    MgPlayerMotionRegisterData(obj, 0x28, HuCharDataIdGet(chr, 0x6C), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x29, HuCharDataIdGet(chr, 0x9B), 0, 0);
    pick = rand8() & 1;
    MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, stardustBattle_WinMotionTbl[pick]), 1, 0x78);
    work->winMotion = stardustBattle_ChrFileTbl[chr] | stardustBattle_WinMotionTbl[pick];
    MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x39), 1, 0x3C);
    work->loseMotion = stardustBattle_ChrFileTbl[chr] | 0x39;
    MgPlayerMotionSet(obj, 0);
    MgPlayerHitFlagSet(obj, 0, 2);
    work->moving = 0;
    work->moveTime = 0;
    work->resultMotion = -1;
    work->frame = 0;
    work->unk08 = 0;
    work->heldStar = -1;
    work->carryAnimOn = 0;
    work->grabFrame = 0;
    work->hitStar = -1;
    work->modelSwapped = 0;
    work->invincibleTimer = 0;
    stardustBattle_PlayerModelSwap(1);
    obj->func = stardustBattle_PlayerUpdate;
    omSetStatBit(obj, 0xA0);
}

// Run the player: controls, stage behaviour, stars and being hit.
void stardustBattle_PlayerUpdate(omObjData *obj) {
    s16 busy = 0;
    StardustPlayerWork *work = (StardustPlayerWork *)stardustBattle_ObjGetData(obj);
    HmfModel *model = &HmfModelData[obj->model[0]];
    StardustCharaWork *chara = obj->data;
    u16 button;
    s16 stickX;
    s16 stickY;

    if ((u16)omPauseChk() + D_800D6A90_main != 0) {
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        return;
    }
    if (work->func[0] != NULL) {
        work->func[0](obj);
    }
    button = D_800D5558_main[work->pad];
    stickX = D_800CBB6E_main[work->pad];
    stickY = D_800D20A1_main[work->pad];
    if (model->unk06 == obj->motion[0x27]) {
        D_800D5558_main[work->pad] = 0;
        D_800CBB6E_main[work->pad] = D_800D20A1_main[work->pad] = 0;
    } else if (work->heldStar != -1) {
        D_800D5558_main[work->pad] &= ~0x4000;
    }
    if (work->func[1] != NULL) {
        work->func[1](obj);
    }
    MgPlayerMain(obj);
    if (MgPlayerStateGet(obj) & 0x8C00) {
        busy = 1;
    }
    if (work->func[2] != NULL) {
        work->func[2](obj);
    }
    D_800D5558_main[work->pad] = button;
    D_800CBB6E_main[work->pad] = stickX;
    D_800D20A1_main[work->pad] = stickY;
    stardustBattle_PlayerStarUpdate(obj, busy);
    if (busy == 0 && work->invincibleTimer == 0 && MgFlowStateGet() == 2) {
        work->hitStar = stardustBattle_StarHitCheck(obj, 0, NULL);
        if (work->hitStar != -1) {
            if (work->hitStar == 0xFF) {
                work->invincibleTimer = 90;
            } else {
                stardustBattle_PlayerHit = 1;
            }
            chara->unk40 = D_800EB770_minigame;
            chara->velY = -(D_800EB744_minigame * 0.65f);
            MgPlayerMotionSet(obj, 9);
        }
        stardustBattle_PlayerPushOut(obj);
    }
    stardustBattle_PlayerBoundsClamp(obj);
    if (stardustBattle_StageGet() == 1) {
        Hu3DModelAttrChange(obj->model[1], 4, 4);
    }
    work->pos.x = obj->trans.x;
    work->pos.y = obj->trans.y;
    work->pos.z = obj->trans.z;
    if (work->invincibleTimer != 0) {
        if (work->frame & 1) {
            Hu3DModelAttrChange(obj->model[0], 4, 4);
        } else {
            Hu3DModelAttrChange(obj->model[0], 4, 0);
        }
        work->invincibleTimer--;
        if (work->invincibleTimer == 0) {
            Hu3DModelAttrChange(obj->model[0], 4, 0);
        }
    }
    work->frame++;
}

// Grab, carry and throw a star.
void stardustBattle_PlayerStarUpdate(omObjData *obj, s16 busy) {
    f32 mtx[4][4];
    StardustPlayerWork *work = (StardustPlayerWork *)stardustBattle_ObjGetData(obj);
    HmfModel *model = &HmfModelData[obj->model[0]];
    StardustCharaWork *chara = obj->data;
    StardustStar *p;
    f32 rate;
    f32 x;
    f32 y;
    f32 z;
    s16 frame;

    if (MgFlowStateGet() == 2 && busy == 0) {
        switch (work->heldStar) {
            case -1:
                if (chara->unk5C == 0x40) {
                    frame = HmfModelData[obj->model[0]].unk40;
                    if (HmfModelData[obj->model[0]].unk04 == 0xFF) {
                        if (frame < 10.0f || frame > 20.0f) {
                            break;
                        }
                        work->heldStar = stardustBattle_StarGrab(obj);
                        if (work->heldStar != -1) {
                            stardustBattle_ObjHookMtxGet(obj, "item_hook", mtx[0]);
                            work->grabFrame = 1;
                            work->carryAnimOn = 0;
                        }
                    }
                }
                break;
            case -2:
                if (model->unk58 >= D_800CCF58_main[model->unk06].unk02) {
                    HmfModelData[obj->model[0]].unk06 = 0xFF;
                    work->heldStar = -1;
                }
                break;
            default:
                stardustBattle_ObjHookMtxGet(obj, "item_hook", mtx[0]);
                if (work->grabFrame < 5) {
                    rate = work->grabFrame / 5.0f;
                    if (rate < 0.0f) {
                        rate = 0.0f;
                    } else if (rate > 1.0f) {
                        rate = 1.0f;
                    }
                    p = stardustBattle_StarGet(work->heldStar);
                    if (p != NULL) {
                        x = stardustBattle_Lerp(rate, p->grabPos.x, mtx[3][0]);
                        y = stardustBattle_Lerp(rate, p->grabPos.y, mtx[3][1]);
                        z = stardustBattle_Lerp(rate, p->grabPos.z, mtx[3][2]);
                        stardustBattle_Lerp(rate, 0.0f, chara->rotY);
                        stardustBattle_StarPosSet(work->heldStar, x, y, z);
                        mtx[3][0] = mtx[3][1] = mtx[3][2] = 0.0f;
                        stardustBattle_MtxLerp(stardustBattle_IdentityMtx[0], mtx[0], HmfModelData[p->model[p->curModel]].mtx, rate);
                        stardustBattle_StarRotSet(work->heldStar, 0.0f, 0.0f, 0.0f);
                    } else {
                        stardustBattle_StarPosSet(work->heldStar, mtx[3][0], mtx[3][1], mtx[3][2]);
                        stardustBattle_StarRotSet(work->heldStar, 0.0f, chara->rotY, 0.0f);
                        work->grabFrame = 5;
                    }
                    work->grabFrame++;
                } else {
                    stardustBattle_StarPosSet(work->heldStar, mtx[3][0], mtx[3][1], mtx[3][2]);
                    p = stardustBattle_StarGet(work->heldStar);
                    if (p != NULL) {
                        mtx[3][0] = mtx[3][1] = mtx[3][2] = 0.0f;
                        Hu3DMtxCopy((f32(*)[4])HmfModelData[p->model[p->curModel]].mtx, mtx);
                        stardustBattle_StarRotSet(work->heldStar, 0.0f, 0.0f, 0.0f);
                    } else {
                        stardustBattle_StarRotSet(work->heldStar, 0.0f, chara->rotY, 0.0f);
                    }
                }
                if (work->carryAnimOn == 0 && model->unk06 != obj->motion[0x26]) {
                    if (chara->unk5C == 0x40) {
                        if ((s16)HmfModelData[obj->model[0]].unk40 >= 28) {
                            Hu3DMotionOverlaySet(obj->model[0], obj->motion[0x26], 0);
                            work->carryAnimOn = 1;
                        }
                    } else {
                        Hu3DMotionOverlaySet(obj->model[0], obj->motion[0x26], 0);
                        work->carryAnimOn = 1;
                    }
                }
                if (model->unk06 == obj->motion[0x26] && (D_800D5558_main[work->pad] & 0x4000)) {
                    if (chara->unk5C != 0x40) {
                        Hu3DMotionOverlaySet(obj->model[0], obj->motion[0x27], 0);
                        model->unk5C = 2.0f;
                    }
                } else if (model->unk06 == obj->motion[0x27]) {
                    if (model->unk58 >= D_800CCF58_main[model->unk06].unk02 * 0.5f) {
                        stardustBattle_StarRotSet(work->heldStar, 0.0f, chara->rotY, 0.0f);
                        stardustBattle_StarThrow(work->heldStar);
                        work->heldStar = -2;
                    }
                }
                break;
        }
    } else {
        if (work->heldStar >= 0) {
            p = stardustBattle_StarGet(work->heldStar);
            if (p != NULL) {
                Hu3DModelScaleSet(HuParticleBurstStart(stardustBattle_PuffFxNo, p->pos.x, p->pos.y, p->pos.z), 2.0f, 2.0f, 2.0f);
                stardustBattle_StarRemove(work->heldStar);
            }
            work->heldStar = -1;
        }
        if (model->unk06 != 0xFF) {
            HmfModelData[obj->model[0]].unk06 = 0xFF;
        }
    }
}

// Switch the player's behaviour to a stage's.
void stardustBattle_PlayerStageSet(omObjData *obj, s16 mode) {
    StardustPlayerView *work;

    if (obj != NULL) {
        work = stardustBattle_ObjGetData(obj);
        if (work->exitFunc != NULL) {
            work->exitFunc(obj);
            work->exitFunc = NULL;
        }
        if (stardustBattle_StageEnterTbl[mode] != NULL) {
            stardustBattle_StageEnterTbl[mode](obj);
        }
        work->inputFunc = stardustBattle_StageInputTbl[mode];
        work->moveFunc = stardustBattle_StageMoveTbl[mode];
        work->exitFunc = stardustBattle_StageExitTbl[mode];
    }
}

// Swap the player's two sets of model data.
s16 stardustBattle_PlayerModelSwap(s16 mode) {
    omObjData *player = D_800EC598_minigame[0];
    StardustPlayerView *work = stardustBattle_ObjGetData(player);
    HmfModel *model0 = &HmfModelData[player->model[0]];
    HmfModel *model9 = &HmfModelData[player->model[9]];
    HmfData *hmf;

    if (work->modelSwapped == mode) {
        return mode;
    }
    hmf = model9->hmf;
    model9->hmf = model0->hmf;
    model0->hmf = hmf;
    work->modelSwapped = mode;
    return mode;
}

// Turn the player toward the boss.
void stardustBattle_PlayerFaceBoss(f32 speed) {
    omObjData *player = D_800EC598_minigame[0];
    StardustCharaWork *work = player->data;

    work->rotY = stardustBattle_AngleStep(
        atan2df(stardustBattle_BossObj->trans.x - player->trans.x, stardustBattle_BossObj->trans.z - player->trans.z),
        work->rotY, speed);
}

// Start the player's entrance.
s16 stardustBattle_PlayerEntranceStart(void) {
    StardustPlayerView *work;

    if (D_800EC280_minigame == 0) {
        return 0;
    }
    work = stardustBattle_ObjGetData(D_800EC598_minigame[0]);
    work->extraFunc = stardustBattle_PlayerEntrance;
    work->entranceStep = 0;
    return 1;
}

typedef struct StardustEntranceView {
    /* 0x00 */ char unk00[0x3A];
    /* 0x3A */ s16 step;
    /* 0x3C */ s16 timer;
    /* 0x3E */ char unk3E[0x2E];
    /* 0x6C */ void (*extraFunc)(omObjData *);
} StardustEntranceView;

// Whether the entrance is over.
s16 stardustBattle_PlayerEntranceDone(void) {
    StardustEntranceView *work;

    if (D_800EC280_minigame == 0) {
        return 0;
    }
    work = (StardustEntranceView *)stardustBattle_ObjGetData(D_800EC598_minigame[0]);
    if (work->extraFunc != stardustBattle_PlayerEntrance || work->step < 2 || work->timer < 22.5f) {
        return 0;
    }
    return 1;
}

// Have the camera follow the player.
void stardustBattle_CameraFollowStart(void) {
    if (D_800EC280_minigame != 0) {
        stardustBattle_ObjGetData(D_800EC598_minigame[0])->extraFunc = stardustBattle_CameraFollowPlayer;
    }
}

// Start waiting to show the win or lose motion.
void stardustBattle_PlayerResultStart(void) {
    if (D_800EC280_minigame != 0) {
        stardustBattle_ObjGetData(D_800EC598_minigame[0])->extraFunc = stardustBattle_PlayerResultMotion;
    }
}

// Stop the camera following.
void stardustBattle_PlayerExtraClear(void) {
    if (D_800EC280_minigame != 0) {
        stardustBattle_ObjGetData(D_800EC598_minigame[0])->extraFunc = NULL;
    }
}

// The player's entrance motions.
void stardustBattle_PlayerEntrance(omObjData *obj) {
    StardustEntranceView *work = (StardustEntranceView *)stardustBattle_ObjGetData(obj);

    switch (work->step) {
        case 0:
            MgPlayerMotionSet(obj, 40);
            work->step++;
            break;
        case 1:
            if (MgPlayerStateGet(obj) == 1) {
                MgPlayerMotionSet(obj, 41);
                work->step++;
                work->timer = 0;
            }
            break;
        case 2:
            work->timer++;
            if (MgPlayerStateGet(obj) == 1) {
                work->extraFunc = NULL;
                work->timer = 0;
                work->step = 0;
            }
            break;
    }
}

void stardustBattle_CameraMoveTo(f32, f32, f32, f32, f32, f32, f32, s32);

// Move the camera with the player.
void stardustBattle_CameraFollowPlayer(omObjData *obj) {
    f32 x = obj->trans.x;
    f32 z = obj->trans.z;

    if (x > 200.0) {
        x = 200.0f;
    } else if (x < -200.0) {
        x = -200.0f;
    }
    if (z > 300.0) {
        z = 300.0f;
    }
    stardustBattle_CameraMoveTo(x, 65535.0f, z, 65535.0f, 65535.0f, 65535.0f, 65535.0f, 1);
}

// Turn to the front if needed, then play the win or lose motion.
void stardustBattle_PlayerResultMotion(omObjData *obj) {
    StardustPlayerView *unk = stardustBattle_ObjGetData(D_800EC598_minigame[0]);
    StardustResultView *work = obj->data;

    if (unk->resultMotion != -1 && work->velY == 1000.0f && !(MgPlayerStateGet(obj) & 0x8C00)) {
        if (unk->resultMotion == 13) {
            if (stardustBattle_AngleDiff(0.0f, work->rotY) < 5.0f) {
                work->rotY = 0.0f;
            } else {
                work->rotY = stardustBattle_AngleStep(0.0f, work->rotY, 5.0f);
                return;
            }
        }
        HmfModelData[obj->model[0]].unk06 = 0xFF;
        MgPlayerMotionForce(obj, unk->resultMotion);
        CharVoicePlayPanPlayer((unk->resultMotion == 13) ? unk->winMotion : unk->loseMotion, -1, unk->playerNo);
        unk->resultMotion = -1;
    }
}

// First stage: set the jump values.
void stardustBattle_SkyEnter(void) {
    D_800EB744_minigame = 1.47f;
    D_800EB748_minigame = 0.15f;
    D_800EB774_minigame = 1.7f;
}

// Does nothing.
void stardustBattle_SkyInput(void) {
}

// Does nothing.
void stardustBattle_SkyMove(void) {
}

// Water stage: lower the jump values.
void stardustBattle_WaterEnter(omObjData *obj) {
    StardustPlayerView *work = stardustBattle_ObjGetData(obj);

    D_800EB744_minigame = 1.029f;
    D_800EB748_minigame = 0.105000004f;
    D_800EB774_minigame = 1.19f;
    work->frame = 0;
}

// Water stage: limit the stick to a slower speed.
void stardustBattle_WaterInput(omObjData *obj) {
    StardustPlayerView *work = stardustBattle_ObjGetData(obj);
    f32 x = D_800CBB6E_main[work->pad];
    f32 y = D_800D20A1_main[work->pad];
    f32 len;

    if (x > 60.0f) {
        x = 60.0f;
    } else if (x < -60.0f) {
        x = -60.0f;
    } else {
        x = D_800CBB6E_main[work->pad];
    }
    if (y > 60.0f) {
        y = 60.0f;
    } else if (y < -60.0f) {
        y = -60.0f;
    } else {
        y = D_800D20A1_main[work->pad];
    }
    if (fabs(x) < 8.0) {
        x = 0.0f;
    }
    if (fabs(y) < 8.0) {
        y = 0.0f;
    }
    len = sqrtf(x * x + y * y);
    if (len != 0.0f) {
        len = 1.0f / len;
    } else {
        len = 0.0f;
    }
    D_800CBB6E_main[work->pad] = x * len * 60.0f * 0.8f;
    D_800D20A1_main[work->pad] = y * len * 60.0f * 0.8f;
}

// Water stage: time how long the stick is held. Its ripple branch never runs.
void stardustBattle_WaterMove(omObjData *obj) {
    StardustMoveView *work = (StardustMoveView *)stardustBattle_ObjGetData(obj);
    s32 x, y;
    s32 pad;

    if (obj->trans.y == 0.0f) {
        pad = work->pad;
        x = D_800CBB6E_main[pad];
        if (x < 0) {
            x = -x;
        }
        if (x >= 17) {
            work->moving = 1;
        } else {
            y = D_800D20A1_main[pad];
            if (y < 0) {
                y = -y;
            }
            if (y < 17) {
                work->moving = 0;
            } else {
                work->moving = 1;
            }
        }
    } else {
        work->moving = 0;
    }
    if (work->moving != 0) {
        work->moveTime++;
    } else {
        work->moveTime = 0;
    }
    if (stardustBattle_BossRippleOn != 1) {
        if ((obj->trans.y != 0.0f || !(work->posY > 0.0f)) && work->moving != 0 && work->moveTime == 20) {
            work->moveTime = 0;
        }
        if (!(work->frame & 0xF)) {
            stardustBattle_WaveStart(stardustBattle_BossObj->trans.x, stardustBattle_BossObj->trans.z, 37.5f, 7.5000005f, 0.0f, 0.0f);
        }
    }
}

// Mirror stage: make the player's reflection.
void stardustBattle_MirrorEnter(omObjData *obj) {
    StardustMirrorView *work = (StardustMirrorView *)stardustBattle_ObjGetData(obj);
    HmfModel *src = &HmfModelData[obj->model[0]];
    HmfModel *dst;

    D_800EB744_minigame = 1.47f;
    D_800EB748_minigame = 0.15f;
    D_800EB774_minigame = 1.7f;
    obj->model[10] = ModelRead3(D_800A178C_main[work->chr][0] | D_800A178C_main[work->chr][1], 0x689);
    Hu3DModelFaceReverse(obj->model[10]);
    Hu3DModelRemakeStatic(obj->model[10]);
    Hu3DModelDynamicFree(obj->model[10]);
    dst = &HmfModelData[obj->model[10]];
    work->savedMotion = dst->unk02;
    dst->unk02 = src->unk02;
    dst->unk40 = src->unk40;
    dst->unk44 = 0.0f;
    dst->unk04 = src->unk04;
    dst->unk4C = src->unk4C;
    dst->unk50 = 0.0f;
    dst->unk06 = src->unk06;
    dst->unk58 = src->unk58;
    dst->unk5C = 0.0f;
    dst->unk0C = src->unk0C;
    dst->unk0E = src->unk0E;
    guMtxIdentF((void *)dst->mtx);
    Hu3DMtxScaleApply(dst->mtx, 1.0f, -1.0f, 1.0f);
}

// Does nothing.
void stardustBattle_MirrorInput(void) {
}

// Keep the reflection matching the player.
void stardustBattle_MirrorMove(omObjData *obj) {
    StardustMirrorCharaView *work;
    HmfModel *src;
    HmfModel *dst;

    if (obj->model[10] != -1) {
        stardustBattle_ObjGetData(obj);
        work = obj->data;
        src = &HmfModelData[obj->model[0]];
        dst = &HmfModelData[obj->model[10]];
        Hu3DModelPosSet(obj->model[10], obj->trans.x, -obj->trans.y, obj->trans.z);
        Hu3DModelRotSet(obj->model[10], obj->rot.x, work->rotY, obj->rot.z);
        dst->unk02 = src->unk02;
        dst->unk40 = src->unk40;
        dst->unk44 = 0.0f;
        dst->unk04 = src->unk04;
        dst->unk4C = src->unk4C;
        dst->unk50 = 0.0f;
        dst->unk06 = src->unk06;
        dst->unk58 = src->unk58;
        dst->unk5C = 0.0f;
        dst->unk0C = src->unk0C;
        dst->unk0E = src->unk0E;
    }
}

// Remove the reflection.
void stardustBattle_MirrorExit(omObjData *obj) {
    StardustPlayerView *work = stardustBattle_ObjGetData(obj);
    HmfModel *model = &HmfModelData[obj->model[10]];

    model->unk02 = work->savedMotionLow;
    model->unk04 = 0xFF;
    model->unk06 = 0xFF;
    Hu3DModelKill(obj->model[10]);
    obj->model[10] = -1;
}

// Allocate the stage's data and add its object.
void stardustBattle_StageCreate(void) {
    StardustStageWork *work;
    omObjData *obj;

    work = HuMemAllocTag(0x38, 0x7918);
    stardustBattle_StageWork = work;
    memset(work, 0, 0x38);
    work->stage = -1;
    work->pointNum = 0;
    work->points = 0;
    work->waves = 0;
    work->update = 0;
    work->cleanup = 0;
    obj = omAddObj(3, 8, 0, -1, stardustBattle_StageInit);
    D_800EC1C0_minigame[D_800EBE28_minigame] = obj;
    omSetStatBit(obj, 0xA0);
    stardustBattle_ObjSetData(D_800EC1C0_minigame[D_800EBE28_minigame], (u32)work);
    D_800EBE28_minigame++;
    MgStageObjSet(0);
}

void stardustBattle_StageSet(s16);
void stardustBattle_StageUpdate(omObjData *obj);

// Load the sky and set the first stage.
void stardustBattle_StageInit(omObjData *obj) {
    StardustStageWork *work = (StardustStageWork *)stardustBattle_ObjGetData(obj);
    u8 *cam;
    HmfData *hmf;

    cam = HuMemAllocTag(0xB4, 0x7918);
    obj->data = cam;
    memset(cam, 0, 0xB4);
    cam[3] = 1;
    cam[4] = 0;
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 1.0f);
    MgFloorGripSet(obj, 10.0f);
    MgObjFlagSet(obj, 2, 0);
    stardustBattle_StageSet(0);
    obj->model[2] = ModelRead3(0x62000A, 0x19);
    Hu3DModelScaleSet(obj->model[2], 1.75f, 1.5f, 1.5f);
    Hu3DModelPosSet(obj->model[2], 0.0f, -200.0f, 0.0f);
    Hu3DModelVtxBufferCopy(obj->model[2]);
    hmf = HmfModelData[obj->model[2]].hmf;
    work->tex0 = Hu3DObjIndexGet(hmf, "stardast-cyl10");
    work->tex1 = Hu3DObjIndexGet(hmf, "stardast-cyl5_1");
    work->u0 = work->v0 = 0.0f;
    work->u1 = work->v1 = 0.0f;
    work->cometU = work->cometV = 0.0f;
    obj->func = stardustBattle_StageUpdate;
}

// Scroll the sky and run the current stage.
void stardustBattle_StageUpdate(omObjData *obj) {
    StardustStageWork *work = (StardustStageWork *)stardustBattle_ObjGetData(obj);

    if ((u16)omPauseChk() + D_800D6A90_main == 0) {
        work->v0 += 2.0f;
        if (work->v0 >= 64.0f) {
            work->v0 -= 128.0f;
        }
        work->u1 -= 0.25f;
        if (work->u1 <= -32.0f) {
            work->u1 += 64.0f;
        }
    }
    stardustBattle_TexScroll(obj->model[2], work->u0, work->v0, 0x40, 0x40, work->tex0);
    stardustBattle_TexScroll(obj->model[2], work->u1, work->v1, 0x20, 0x20, work->tex1);
    if (work->update != NULL) {
        work->update(obj);
    }
}

typedef struct StardustHmfPart {
    /* 0x00 */ char unk00[0x28];
    /* 0x28 */ s16 vtxStart;
    /* 0x2A */ s16 vtxCount;
    /* 0x2C */ char unk2C[0x3C];
} StardustHmfPart; // sizeof 0x68

// Offset the texture coordinates of one part of a model.
void stardustBattle_TexScroll(s16 index, f32 du, f32 dv, s32 w, s32 h, s32 partNo) {
    HmfData *hmf = HmfModelData[index].hmf;
    StardustHmfPart *parts;
    s32 idx;
    Vtx_t *src;
    Vtx_t *dst;
    u16 u;
    u16 v;
    u16 ws;
    u16 hs;
    s16 i;
    s16 n;

    if (hmf == NULL) {
        return;
    }
    idx = (s16)partNo;
    parts = (StardustHmfPart *)hmf->unk60;
    n = parts[idx].vtxCount;
    src = &((Vtx_t *)hmf->unk40)[parts[idx].vtxStart];
    dst = &hmf->unk44[D_800D2008_main][parts[idx].vtxStart].v;
    ws = w << 5;
    hs = h << 5;
    u = du * 32.0f;
    v = dv * 32.0f;
    if (du < 0.0f) {
        du = -du;
    }
    if (dv < 0.0f) {
        dv = -dv;
    }
    if (du * 32.0f > ws) {
        u %= ws;
    }
    if (dv * 32.0f > hs) {
        v %= hs;
    }
    for (i = 0; i < n; i++) {
        dst->tc[0] = u + src->tc[0];
        dst->tc[1] = v + src->tc[1];
        src++;
        dst++;
    }
}

extern s32 stardustBattle_StageModelTbl[];
extern s32 stardustBattle_StageSkyModelTbl[];
extern s32 stardustBattle_StageModelAttrTbl[];
extern void (*stardustBattle_StageInitTbl[])(omObjData *);
extern void (*stardustBattle_StageCleanupTbl[])(omObjData *);

// Change to another stage.
void stardustBattle_StageSet(s16 mode) {
    omObjData *obj;
    StardustStageWork *work;

    if (D_800EBE28_minigame == 0 || D_800EC280_minigame == 0) {
        return;
    }
    obj = D_800EC1C0_minigame[D_800EBE28_minigame - 1];
    work = (StardustStageWork *)stardustBattle_ObjGetData(obj);
    if (work->stage != mode) {
        stardustBattle_PlayerStageSet(D_800EC598_minigame[0], mode);
        if (work->cleanup != NULL) {
            work->cleanup(obj);
            work->cleanup = NULL;
        }
        work->stage = mode;
        work->update = stardustBattle_StageInitTbl[mode];
        work->cleanup = stardustBattle_StageCleanupTbl[mode];
        if (obj->model[0] != -1) {
            Hu3DModelKill(obj->model[0]);
        }
        if (obj->model[1] != -1) {
            Hu3DModelKill(obj->model[1]);
        }
        obj->model[0] = ModelRead3(stardustBattle_StageSkyModelTbl[mode] | 0x620000, 0x699);
        obj->model[1] = ModelRead3(stardustBattle_StageModelTbl[mode] | 0x620000, stardustBattle_StageModelAttrTbl[mode] | 0x299);
        if (work->update != NULL) {
            work->update(obj);
        }
    }
}

// The current stage.
s16 stardustBattle_StageGet(void) {
    if (D_800EBE28_minigame == 0) {
        return 0;
    }
    if (D_800EC280_minigame == 0) {
        return 0;
    }
    return ((StardustStageWork *)stardustBattle_ObjGetData(D_800EC1C0_minigame[D_800EBE28_minigame - 1]))->stage;
}

// Keep the player inside the round arena.
void stardustBattle_PlayerBoundsClamp(omObjData *obj) {
    StardustCharaWork *work = obj->data;
    f32 dist = obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z;
    f32 max = fabs(525.0 - work->radius);

    if (max * max < dist) {
        dist = sqrtf(dist);
        if (dist != 0.0f) {
            dist = max / dist;
        } else {
            obj->trans.x = 0.0f;
            obj->trans.z = max;
            dist = 1.0f;
        }
        obj->trans.x *= dist;
        obj->trans.z *= dist;
    }
}

// Set up the first stage.
void stardustBattle_SkyStageInit(omObjData *obj) {
    StardustStageWork *work = (StardustStageWork *)stardustBattle_ObjGetData(obj);

    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 1.0f);
    MgFloorGripSet(obj, 10.0f);
    work->update = 0;
}

// Group the water's vertices, start the waves.
void stardustBattle_WaterStageInit(omObjData *obj) {
    StardustStageWork *work = (StardustStageWork *)stardustBattle_ObjGetData(obj);
    HmfModel *model = &HmfModelData[obj->model[1]];
    HmfData *hmf = model->hmf;
    StardustPoint *points;
    Vtx *vtx;
    s32 i;
    s32 j;
    f32 dist;
    f32 inv;
    f32 rate;
    f32 x;
    f32 y;
    f32 z;
    f32 px;
    f32 pz;
    f32 radius;

    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 1.5f);
    MgFloorGripSet(obj, 8.0f);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    Hu3DModelExtraTexSet(obj->model[1], "co_y02_DEF");
    hmf->unk60->unk50 |= 0x08000000;
    points = HuMemAlloc(hmf->unk18 * sizeof(StardustPoint));
    memset(points, 0, hmf->unk18 * sizeof(StardustPoint));
    vtx = hmf->unk40;
    work->pointNum = 0;
    for (i = 0; i < hmf->unk18; i++, vtx++) {
        for (j = 0; j < work->pointNum; j++) {
            if (points[j].x != vtx->v.ob[0]) {
                continue;
            }
            if (points[j].y != vtx->v.ob[1]) {
                continue;
            }
            if (points[j].z != vtx->v.ob[2]) {
                continue;
            }
            if (points[j].count < 8) {
                points[j].vtx[points[j].count] = i;
                points[j].count++;
            } else {
                osSyncPrintf("VTX OVER %d \n", i);
            }
            break;
        }
        if (j >= work->pointNum) {
            points[work->pointNum].x = vtx->v.ob[0];
            points[work->pointNum].y = vtx->v.ob[1];
            points[work->pointNum].z = vtx->v.ob[2];
            points[work->pointNum].count = 1;
            points[work->pointNum].vtx[0] = i;
            dist = sqrtf(vtx->v.ob[0] * vtx->v.ob[0] + vtx->v.ob[2] * vtx->v.ob[2]);
            if (dist != 0.0f) {
                inv = 1.0f / dist;
            } else {
                inv = 0.0f;
            }
            dist = dist / 600.0;
            if (dist >= 1.0f) {
                dist = 1.0f;
            }
            rate = sindf(dist * 90.0f);
            x = points[work->pointNum].x * inv * rate * 128.0f;
            z = points[work->pointNum].z * inv * rate * 128.0f;
            y = (1.0f - rate) * 128.0f;
            dist = sqrtf(x * x + y * y + z * z);
            if (dist != 0.0f) {
                inv = 1.0f / dist;
            } else {
                inv = 0.0f;
            }
            x *= inv;
            y *= inv;
            z *= inv;
            points[work->pointNum].normal.x = 0.0f;
            points[work->pointNum].normal.y = 1.0f;
            points[work->pointNum].normal.z = 0.0f;
            points[work->pointNum].height = 0.0f;
            if (sqrtf(points[work->pointNum].x * points[work->pointNum].x + points[work->pointNum].z * points[work->pointNum].z) > 525.0) {
                points[work->pointNum].fixed = 1;
            } else {
                points[work->pointNum].fixed = 0;
            }
            work->pointNum++;
        }
    }
    work->points = HuMemAllocTag(work->pointNum * sizeof(StardustPoint), 31000);
    memcpy(work->points, points, work->pointNum * sizeof(StardustPoint));
    HuMemFree(points);
    stardustBattle_WavesAlloc(obj);
    radius = 0.0f;
    for (i = 0; i < 8; i++) {
        px = (f32)(u8)(rand8() % 100) * 0.01 * 100.0;
        pz = (f32)(u8)(rand8() % 100) * 0.01 * 100.0;
        stardustBattle_WaveStart(px, pz, 31.25f, 7.5000005f, 1.0f, radius);
        radius += 1.2f * 100.0;
    }
    work->update = stardustBattle_WaterStageUpdate;
}

// Move the water's vertices with the waves.
void stardustBattle_WaterStageUpdate(omObjData *obj) {
    StardustStageWork *work = (StardustStageWork *)stardustBattle_ObjGetData(obj);
    StardustPoint *point = work->points;
    HmfModel *model = &HmfModelData[obj->model[1]];
    Vtx *vtx = model->hmf->unk44[D_800D2008_main];
    StardustWave *wave;
    s32 i;
    s32 j;
    s32 y;
    f32 best;
    f32 bestX;
    f32 bestZ;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 rate;
    f32 nx;
    f32 ny;
    f32 nz;

    if ((u16)omPauseChk() + D_800D6A90_main == 0) {
        stardustBattle_WavesUpdate(obj);
    }
    if (work->points == NULL) {
        return;
    }
    for (i = 0; i < work->pointNum; i++, point++) {
        point->height = 50.0f;
        ny = 0.0f;
        best = 0.0f;
        bestX = bestZ = 0.0f;
        wave = work->waves;
        if (wave != NULL) {
            for (j = 0; j < 64; j++, wave++) {
                if (wave->active == 0) {
                    continue;
                }
                dx = point->x - wave->pos.x;
                dz = point->z - wave->pos.z;
                dist = dx * dx + dz * dz;
                if (dist > wave->outerSq) {
                    continue;
                }
                if (dist < wave->innerSq) {
                    continue;
                }
                dist = sqrtf(dist) - wave->radius;
                if (fabs(dist) > wave->curWidth) {
                    continue;
                }
                rate = dist * wave->invWidth;
                ny = cosdf(rate * 180.0f);
                rate = (ny + 1.0f) * 0.5f;
                if (fabs(rate) > fabs(best)) {
                    best = rate;
                    bestX = dx;
                    bestZ = dz;
                }
                rate *= wave->curHeight;
                if (rate > point->height) {
                    point->height = rate;
                }
            }
        }
        if (best != 0.0f) {
            ny = fabs(ny) * (point->height * 0.008);
            rate = 1.0f - ny;
            dist = sqrtf(bestX * bestX + bestZ * bestZ);
            if (dist != 0.0f) {
                dist = 1.0f / dist;
            } else {
                dist = 1.0f;
                bestX = 0.0f;
                bestZ = -1.0f;
            }
            dist *= rate;
            if (best < 0.0f) {
                dist = -dist;
            }
            nx = bestX * dist;
            nz = bestZ * dist;
        } else {
            nx = point->normal.x;
            ny = point->normal.y;
            nz = point->normal.z;
        }
        if (point->fixed != 0) {
            y = 15;
        } else {
            y = point->y + point->height;
        }
        for (j = 0; j < point->count; j++) {
            vtx[point->vtx[j]].n.ob[1] = y;
            vtx[point->vtx[j]].n.n[0] = nx * 127.0f;
            vtx[point->vtx[j]].n.n[1] = ny * 127.0f;
            vtx[point->vtx[j]].n.n[2] = nz * 127.0f;
        }
    }
}

// Free the water.
void stardustBattle_WaterStageExit(void *obj) {
    StardustStageWork *work = (StardustStageWork *)stardustBattle_ObjGetData(obj);

    if (work->points != NULL) {
        HuMemFree(work->points);
    }
    work->points = NULL;
    stardustBattle_WavesFree(obj);
}

// Allocate the ripple list.
void stardustBattle_WavesAlloc(omObjData *obj) {
    StardustStageWork *work = (StardustStageWork *)stardustBattle_ObjGetData(obj);
    StardustWaveSlotView *particle;
    s32 i;

    if (work->waves == NULL) {
        work->waves = HuMemAllocTag(64 * sizeof(StardustWaveSlotView), 31000);
        particle = work->waves;
        memset(particle, 0, 64 * sizeof(StardustWaveSlotView));
        for (i = 0; i < 64; i++, particle++) {
            particle->id = i;
        }
    }
}

// Start a ripple at a point.
s32 stardustBattle_WaveStart(f32 x, f32 z, f32 height, f32 speed, f32 scale, f32 radius) {
    StardustStageWork *work = (StardustStageWork *)stardustBattle_ObjGetData(D_800EC1C0_minigame[0]);
    StardustWave *wave;
    s32 i;

    if (work->waves == NULL) {
        return -1;
    }
    wave = work->waves;
    for (i = 0; i < 64; i++, wave++) {
        if (wave->active == 0) {
            wave->active = 1;
            wave->pos.x = x;
            wave->pos.y = 0.0f;
            wave->pos.z = z;
            wave->height = height;
            wave->speed = speed;
            wave->width = 150.0f;
            wave->radius = radius;
            wave->scale = scale;
            wave->curHeight = wave->height * wave->scale;
            wave->curWidth = wave->width * wave->scale;
            if (wave->curWidth != 0.0f) {
                wave->invWidth = 1.0f / wave->curWidth;
            } else {
                wave->invWidth = 1.0f;
            }
            wave->outerSq = (fabs(wave->radius) + wave->width * wave->scale) * (fabs(wave->radius) + wave->width * wave->scale);
            wave->innerSq = (fabs(wave->radius) - wave->width * wave->scale) * (fabs(wave->radius) - wave->width * wave->scale);
            wave->dist = sqrtf(x * x + z * z);
            return wave->id;
        }
    }
    return -1;
}

// Start a ripple at the water vertex nearest a point.
s16 stardustBattle_WaveStartNear(f32 x, f32 z, f32 height, f32 speed, f32 scale, f32 radius) {
    StardustStageWork *work = (StardustStageWork *)stardustBattle_ObjGetData(D_800EC1C0_minigame[0]);
    StardustPoint *point;
    s32 count;
    s32 best;
    s32 i;
    f32 dist;
    f32 dx;
    f32 dz;

    if (work->waves == NULL) {
        return -1;
    }
    if (work->points == NULL) {
        return -1;
    }
    count = 0;
    point = work->points;
    for (i = 0; i < work->pointNum; i++, point++) {
        dx = point->x - x;
        dz = point->z - z;
        if (fabs(dx) < 100.0 && fabs(dz) < 100.0) {
            stardustBattle_WaveNearList[count].dist = dx * dx + dz * dz;
            stardustBattle_WaveNearList[count].index = i;
            count++;
            if (count >= 32) {
                break;
            }
        }
    }
    if (count != 0) {
        best = stardustBattle_WaveNearList[0].index;
        dist = stardustBattle_WaveNearList[0].dist;
        for (i = 1; i < count; i++) {
            if (stardustBattle_WaveNearList[i].dist < dist) {
                best = stardustBattle_WaveNearList[i].index;
                dist = stardustBattle_WaveNearList[i].dist;
            }
        }
        x = work->points[best].x;
        z = work->points[best].z;
    }
    return stardustBattle_WaveStart(x, z, height, speed, scale, radius);
}

// Spread the ripples.
void stardustBattle_WavesUpdate(omObjData *obj) {
    StardustStageWork *work = (StardustStageWork *)stardustBattle_ObjGetData(obj);
    StardustWave *wave;
    s32 i;

    if (work->waves != NULL) {
        wave = work->waves;
        for (i = 0; i < 64; i++, wave++) {
            if (wave->active != 0) {
                if (wave->scale >= 0.5f) {
                    wave->radius += wave->speed;
                }
                wave->outerSq = (fabs(wave->radius) + wave->width * wave->scale) * (fabs(wave->radius) + wave->width * wave->scale);
                wave->innerSq = (fabs(wave->radius) - wave->width * wave->scale) * (fabs(wave->radius) - wave->width * wave->scale);
                if (wave->scale < 1.0f) {
                    wave->scale += 0.0625f;
                    if (wave->scale >= 1.0f) {
                        wave->scale = 1.0f;
                    }
                }
                wave->curHeight = wave->height * wave->scale;
                wave->curWidth = wave->width;
                if (wave->curWidth != 0.0f) {
                    wave->invWidth = 1.0f / wave->curWidth;
                } else {
                    wave->invWidth = 1.0f;
                }
                if (wave->radius - wave->width * wave->scale - wave->dist >= 600.0) {
                    wave->scale = 0.0f;
                    wave->height = 0.0f;
                    wave->active = 0;
                }
            }
        }
    }
}

// Free the ripple list.
void stardustBattle_WavesFree(void *obj) {
    StardustStageWork *work = (StardustStageWork *)stardustBattle_ObjGetData(obj);

    if (work->waves != NULL) {
        HuMemFree(work->waves);
    }
    work->waves = NULL;
}

// Set up the mirror stage.
void stardustBattle_MirrorStageInit(omObjData *obj) {
    StardustStageWork *work = (StardustStageWork *)stardustBattle_ObjGetData(obj);
    HmfData *hmf = HmfModelData[obj->model[0]].hmf;

    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 0.1f);
    MgFloorGripSet(obj, 5.0f);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    work->cometTex = Hu3DObjIndexGet(hmf, "comet-nagare");
    work->update = stardustBattle_MirrorStageUpdate;
}

// Scroll the mirror stage's comet texture.
void stardustBattle_MirrorStageUpdate(omObjData *obj) {
    StardustStageWork *work = (StardustStageWork *)stardustBattle_ObjGetData(obj);
    f32 *scroll;

    if ((u16)omPauseChk() + D_800D6A90_main == 0) {
        scroll = &work->cometV;
        *scroll += 2.0f;
        if (*scroll >= 64.0f) {
            *scroll -= 128.0f;
        }
    }
    stardustBattle_TexScroll(obj->model[0], work->cometU, *&work->cometV, 0x40, 0x40, work->cometTex);
}

void HuMtxIdentF(f32 *);
void HuAuraColorScaleSet(s16, f32, f32, f32);
void stardustBattle_BossUpdate(omObjData *);
void stardustBattle_StarSlotsCreate(void);
void stardustBattle_RaysCreate(s32);
void stardustBattle_ObjSetData(omObjData *obj, u32 data);

// Add the Millennium Star and set its starting values.
void stardustBattle_BossCreate(void) {
    omObjData *obj;
    StardustBossWork *work;

    stardustBattle_BossObj = obj = omAddObj(1, 4, 2, -1, stardustBattle_BossUpdate);
    stardustBattle_Boss = work = HuMemAllocTag(sizeof(StardustBossWork), 0x7918);
    memset(work, 0, sizeof(StardustBossWork));
    stardustBattle_ObjSetData(obj, (u32)work);
    obj->model[0] = ModelRead3(0xA0122, 0x1AA8);
    HuMtxIdentF(HmfModelData[obj->model[0]].mtx);
    Hu3DMtxTransApply((Mtx *)HmfModelData[obj->model[0]].mtx, 0.0f, 90.0f, 0.0f);
    HuAuraCreateDefault(obj->model[0]);
    HuAuraColorScaleSet(obj->model[0], 0.0f, 0.0f, 1.0f);
    obj->model[1] = ModelRead3(0, 0x149D);
    obj->model[2] = ModelRead3(0xA0122, 0x688);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    HuAuraCreateDefault(obj->model[2]);
    Hu3DMtxRotApply(HmfModelData[obj->model[2]].mtx, 180.0f, 0.0f, 0.0f);
    Hu3DMtxRotApply(HmfModelData[obj->model[2]].mtx, 0.0f, 180.0f, 0.0f);
    Hu3DMtxTransApply((Mtx *)HmfModelData[obj->model[2]].mtx, 0.0f, 90.0f, 0.0f);
    obj->motion[0] = ModelRead3(0xA012C, 0x18);
    obj->motion[1] = ModelRead3(0xA0128, 0x18);
    stardustBattle_RaysCreate(0x10);
    stardustBattle_StarSlotsCreate();
    work->timer = 0;
    work->rippleTimer = 0;
    work->state = 0;
    work->hp = stardustBattle_BossMaxHp;
    work->stage = 0;
    work->nextStage = 0;
    work->riseTimer = 0;
    work->spinSpeed = 0.0f;
    work->heading = (f32)(u8)(rand8() % 100) * 0.01 * 360.0;
    work->knockAngle = 0.0f;
    work->waitTime = 45;
    work->dropNo = 32;
    work->dropTimer = 0;
    work->rayNum = 0;
    work->hitStar = 0;
    work->canBeHit = 0;
    work->riseTimer = 0;
    work->flyTime = 0;
    work->step.x = work->step.y = work->step.z = 0.0f;
    work->target.x = work->target.y = work->target.z = 0.0f;
    work->flyStart.x = work->flyStart.y = work->flyStart.z = 0.0f;
    work->burstPos.x = work->burstPos.y = work->burstPos.z = 0.0f;
    work->speed = 0.0f;
    work->wakePos.x = work->wakePos.y = work->wakePos.z = 0.0f;
    work->tintR = 0.0f;
    work->tintG = 0.0f;
    work->tintB = 1.0f;
    obj->trans.x = 0.0f;
    obj->trans.z = 0.0f;
    obj->trans.y = 600.0f;
}

double fmod(double, double);
extern s16 stardustBattle_StageOrderTbl[];
extern f32 stardustBattle_DropSpeedTbl[];
extern s16 stardustBattle_DropWaitTbl[];
extern s16 stardustBattle_RayWaitTbl[];
u8 MgFlowStateGet(void);
void stardustBattle_StageSet(s16);
s16 stardustBattle_WaveStartNear(f32 x, f32 z, f32 height, f32 speed, f32 scale, f32 radius);
void stardustBattle_BossHeightSet(f32 y, s16 frames);
Vec *stardustBattle_StarSlotGet(s16);
s16 stardustBattle_StarDrop(Vec *pos, f32 speed);
s16 stardustBattle_StarHitCheck(omObjData *, s16, Vec *);
void stardustBattle_RaysPosSet(f32 x, f32 y, f32 z);
void stardustBattle_RaysShow(s16 count);
void stardustBattle_FlashStart(void);
f32 stardustBattle_Lerp(f32 t, f32 from, f32 to);

#define BOSS_RAND16() ((rand8() << 8) | rand8())
#define BOSS_RANDF() ((f32)(u8)(rand8() % 100) * 0.01)

// The Millennium Star: move, drop stars, get hit and change the stage.
void stardustBattle_BossUpdate(omObjData *obj) {
    Vec pos;
    Vec hit;
    Vec prev; // set but never read
    StardustBossWork *work;
    f32 x;
    f32 z;
    s16 interval;

    work = (StardustBossWork *)stardustBattle_ObjGetData(obj);
    if (work->riseTimer != 0) {
        obj->trans.y += work->step.y;
        work->riseTimer--;
    }
    prev.x = obj->trans.x;
    prev.y = obj->trans.y;
    prev.z = obj->trans.z;
    switch (work->state) {
        case 0:
            if (MgFlowStateGet() == 2) {
                work->timer = 0;
                work->state = 1;
            }
            break;
        case 1:
            if (work->timer > 30) {
                work->timer = 0;
                if (stardustBattle_PlayTime < 0x14DC) {
                    work->state = 2;
                }
            }
            break;
        case 2:
            if (work->timer > 30) {
                x = 1.0f - (work->timer - 30) / 15.0f;
            } else {
                if (work->timer == 1) {
                    HuAudFXPlay(0x508);
                }
                x = 1.0f;
            }
            obj->rot.z = sindf(fmod(work->timer * 25.0f, 360.0)) * x * 30.0f;
            if (work->timer > 45.0f) {
                obj->rot.z = 0.0f;
                work->timer = 0;
                work->state = 3;
            }
            break;
        case 3:
            if (work->dropTimer >= stardustBattle_DropWaitTbl[work->stage]) {
                if (work->dropNo >= 10) {
                    stardustBattle_StarSlotsShuffle(10, 10);
                    work->dropNo = 0;
                }
                stardustBattle_StarDrop(stardustBattle_StarSlotGet(work->dropNo), stardustBattle_DropSpeedTbl[work->stage]);
                HuAudFXPlay(0x50D);
                work->dropTimer = 0;
                work->dropNo++;
            }
            work->dropTimer++;
            x = work->target.x - obj->trans.x;
            z = work->target.z - obj->trans.z;
            work->heading = stardustBattle_AngleStep(atan2df(x, z), work->heading, 15.0f);
            obj->trans.x += sindf(work->heading) * work->speed;
            obj->trans.z += cosdf(work->heading) * work->speed;
            if (x * x + z * z < 22500.0) {
                z = BOSS_RAND16() % 360;
                x = fmod((f32)BOSS_RAND16(), 400.0) + 100.0;
                work->target.x = sindf(z) * x;
                work->target.z = cosdf(z) * x;
            }
            if (work->timer > 150.0f) {
                if (work->speed > 0.0f) {
                    work->speed -= 0.01f * 100.0;
                    if (work->speed <= 0.0f) {
                        work->speed = 0.0f;
                        stardustBattle_BossHeightSet(100.0f, 60);
                        work->canBeHit = 1;
                        work->timer = 0;
                        work->state = 4;
                    }
                }
            } else if (work->speed < 0.15f * 100.0) {
                work->speed += 0.01f * 100.0;
            }
            break;
        case 4:
            if (work->timer >= 30) {
                work->timer = 0;
                work->state = 5;
            }
            break;
        case 5:
            if (work->riseTimer == 0) {
                if (work->timer >= work->waitTime) {
                    stardustBattle_BossHeightSet(450.0f, 60);
                    work->timer = 0;
                    work->state = 6;
                }
            } else {
                work->timer = 0;
            }
            break;
        case 6:
            if (work->riseTimer == 0) {
                z = BOSS_RAND16() % 360;
                x = fmod((f32)BOSS_RAND16(), 500.0);
                work->target.x = sindf(z) * x;
                work->target.z = cosdf(z) * x;
                work->canBeHit = 0;
                if (work->hp <= stardustBattle_StageHpTbl[work->stage]) {
                    work->nextStage = work->stage + 1;
                }
                work->timer = 0;
                if (work->stage != work->nextStage && stardustBattle_StageChangeOn != 0 && stardustBattle_PlayTime < 0x1482) {
                    HuAudFXPlay(0x50E);
                    work->state = 8;
                } else if (stardustBattle_PlayTime < 0x14DC) {
                    work->state = 2;
                } else {
                    work->state = 1;
                }
            }
            break;
        case 7:
            work->canBeHit = 0;
            z = 1.0f - work->timer / 9.99f;
            obj->trans.x += work->step.x;
            obj->trans.z += work->step.z;
            obj->rot.z = -(sindf(work->knockAngle) * z * 45.0f);
            obj->rot.x = cosdf(work->knockAngle) * z * 45.0f;
            if (work->timer & 1) {
                obj->trans.x += 50.0;
            } else {
                obj->trans.x -= 50.0;
            }
            if (work->timer >= 9.99f) {
                work->canBeHit = 0;
                z = work->hp / 9.0f;
                work->tintR = stardustBattle_Lerp(z, 1.0f, 0.0f);
                work->tintB = stardustBattle_Lerp(z, 0.0f, 1.0f);
                obj->rot.z = obj->rot.x = 0.0f;
                work->timer = 0;
                if (work->hp != 0 && MgFlowStateGet() == 2) {
                    stardustBattle_BossHeightSet(450.0f, 30);
                    work->state = 6;
                } else {
                    work->state = 12;
                }
            }
            break;
        case 8:
            if (work->timer >= 15.0f) {
                if (work->spinSpeed < 45.0f) {
                    work->spinSpeed += 5.0f;
                }
                obj->rot.y += work->spinSpeed;
                if (obj->rot.y > 360.0f) {
                    obj->rot.y -= 360.0f;
                }
                if (work->timer >= 45.0f) {
                    WipeColorSet(255, 255, 255);
                    WipeCreateOut(11, 30);
                    work->timer = 0;
                    work->state = 9;
                    HuAudFXPlay(0x509);
                }
            }
            break;
        case 9:
            obj->rot.y += work->spinSpeed;
            if (obj->rot.y > 360.0f) {
                obj->rot.y -= 360.0f;
            }
            if (WipeStatGet() == 0) {
                stardustBattle_StageSet(stardustBattle_StageOrderTbl[work->nextStage]);
                work->stage = work->nextStage;
                obj->rot.y = 0.0f;
                work->spinSpeed = 0.0f;
                WipeColorSet(255, 255, 255);
                WipeCreateIn(11, 15);
                switch (work->stage) {
                    case 1:
                        HuAudFXPlay(0x50F);
                        break;
                    case 2:
                        HuAudFXPlay(0x510);
                        break;
                }
                work->timer = 0;
                work->state = 10;
            }
            break;
        case 10:
            if (WipeStatGet() == 0) {
                work->timer = 0;
                work->state = 1;
            }
            break;
        case 11:
            work->canBeHit = 0;
            obj->rot.x = stardustBattle_AngleStep(0.0f, obj->rot.x, 10.0f);
            obj->rot.y = stardustBattle_AngleStep(0.0f, obj->rot.y, 10.0f);
            obj->rot.z = stardustBattle_AngleStep(0.0f, obj->rot.z, 10.0f);
            if (stardustBattle_AngleDiff(0.0f, obj->rot.x) < 10.0f && stardustBattle_AngleDiff(0.0f, obj->rot.y) < 10.0f &&
                stardustBattle_AngleDiff(0.0f, obj->rot.z) < 10.0f) {
                obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
                work->state = 12;
            }
            break;
        case 13:
            work->canBeHit = 0;
            z = (f32)work->timer / work->flyTime;
            if (z > 1.0f) {
                z = 1.0f;
            } else if (z < 0.0f) {
                z = 0.0f;
            }
            z = sindf(z * 90.0f);
            obj->trans.x = stardustBattle_Lerp(z, work->flyStart.x, work->target.x);
            obj->trans.y = stardustBattle_Lerp(z, work->flyStart.y, work->target.y);
            obj->trans.z = stardustBattle_Lerp(z, work->flyStart.z, work->target.z);
            if (work->timer >= work->flyTime) {
                obj->trans.x = work->target.x;
                obj->trans.y = work->target.y;
                obj->trans.z = work->target.z;
                work->flyTime = 0;
                work->timer = 0;
                work->state = 14;
            }
            break;
        case 12:
        case 14:
            work->canBeHit = 0;
            break;
        case 15:
            break;
        case 16:
            if (work->timer < 30) {
                obj->rot.x = sindf(work->timer / 30.0f * 90.0f) * 30.0f;
            } else if (work->timer > 90.0f) {
                obj->rot.x = 30.0f - sindf((work->timer - 90.0f) / 30.0f * 90.0f) * 30.0f;
                if (work->timer > 120.0f) {
                    obj->rot.x = 0.0f;
                    work->timer = 0;
                    work->state = 0;
                }
            }
            break;
        case 17:
            if (work->spinSpeed < 22.5f) {
                work->spinSpeed += 5.0f;
            } else {
                work->spinSpeed = 22.5f;
            }
            obj->rot.y += work->spinSpeed;
            if (obj->rot.y > 360.0f) {
                obj->rot.y -= 360.0f;
            }
            if (work->timer & 1) {
                obj->trans.y = work->burstPos.y + 0.05f * 100.0 + BOSS_RANDF() * (0.05f * 100.0);
            } else {
                obj->trans.y = work->burstPos.y - 0.05f * 100.0 - BOSS_RANDF() * (0.05f * 100.0);
            }
            stardustBattle_RaysPosSet(work->burstPos.x, work->burstPos.y + 0.8f * 100.0, work->burstPos.z);
            if (work->rayNum <= 16) {
                if ((u16)work->rayNum < 4) {
                    if (work->timer >= stardustBattle_RayWaitTbl[work->rayNum]) {
                        HuAudFXPlay(0x50A);
                        work->rayNum++;
                        work->timer = 0;
                    }
                } else if (work->timer & 1) {
                    HuAudFXPlay(0x50A);
                    work->rayNum++;
                }
                if (work->rayNum < 16) {
                    stardustBattle_RaysShow(work->rayNum);
                } else {
                    stardustBattle_FlashStart();
                }
            }
            if (!(work->timer & 7)) {
                pos.x = work->burstPos.x + (0.5 - BOSS_RANDF()) * 100.0 * 2.0;
                pos.z = work->burstPos.z + (0.5 - BOSS_RANDF()) * 100.0 * 2.0;
                pos.y = work->burstPos.y + BOSS_RANDF() * 150.0;
                Hu3DModelScaleSet(HuParticleBurstStart(stardustBattle_PuffFxNo, pos.x, pos.y, pos.z), 2.0f, 2.0f, 2.0f);
            }
            break;
    }
    if (work->canBeHit != 0) {
        work->hitStar = stardustBattle_StarHitCheck(obj, 1, &hit);
        if (work->hitStar != -1) {
            if (work->hp != 0) {
                work->hp--;
            }
            work->waitTime -= 4;
            if (work->waitTime < 15.0f) {
                work->waitTime = 15;
            }
            work->knockAngle = atan2df(hit.x, hit.z);
            work->step.x = sindf(work->knockAngle) * 100.0 * (1.0f / 9.99f);
            work->step.z = cosdf(work->knockAngle) * 100.0 * (1.0f / 9.99f);
            work->state = 7;
            work->timer = 0;
        }
    }
    HuAuraColorScaleSet(obj->model[0], work->tintR, work->tintG, work->tintB);
    x = obj->trans.x;
    z = obj->trans.z;
    if ((x - work->wakePos.x) * (x - work->wakePos.x) + (z - work->wakePos.y) * (z - work->wakePos.y) > (0.1f * 100.0) * (0.1f * 100.0)) {
        interval = 8;
        work->wakePos.z = stardustBattle_AngleStep(atan2df(x - work->wakePos.x, z - work->wakePos.y), work->wakePos.z, 10.0f);
        work->wakePos.x += sindf(work->wakePos.z) * 100.0 * (1.0f / 15.0f);
        work->wakePos.y += cosdf(work->wakePos.z) * 100.0 * (1.0f / 15.0f);
    } else {
        interval = 16;
    }
    if (stardustBattle_BossRippleOn == 1 && stardustBattle_StageGet() == 1 && work->rippleTimer >= interval) {
        if (interval != 16) {
            stardustBattle_WaveStart(work->wakePos.x, work->wakePos.y, 43.75f, 7.5000005f, 0.125f, 50.0f);
        } else {
            stardustBattle_WaveStartNear(work->wakePos.x, work->wakePos.y, 43.75f, 7.5000005f, 0.125f, 50.0f);
        }
        work->rippleTimer = 0;
    }
    if (stardustBattle_StageGet() != 1 && obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z < 275625.0) {
        z = 1.0 - obj->trans.y * 0.001;
        if (z < 0.2f) {
            z = 0.2f;
        }
        Hu3DModelAttrChange(obj->model[1], 4, 0);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
        Hu3DModelScaleSet(obj->model[1], z * 1.5f, 1.0f, z * 1.5f);
    } else {
        Hu3DModelAttrChange(obj->model[1], 4, 4);
    }
    if (stardustBattle_StageGet() == 2) {
        Hu3DModelAttrChange(obj->model[2], 4, 0);
        Hu3DModelPosSet(obj->model[2], obj->trans.x, -obj->trans.y, obj->trans.z);
        Hu3DModelRotSet(obj->model[2], obj->rot.x, obj->rot.y, obj->rot.z);
        HmfModelData[obj->model[2]].unk02 = HmfModelData[obj->model[0]].unk02;
        HmfModelData[obj->model[2]].unk40 = HmfModelData[obj->model[0]].unk40;
    } else {
        Hu3DModelAttrChange(obj->model[2], 4, 4);
    }
    work->timer++;
    work->rippleTimer++;
}

// Move the boss to a height over some frames.
void stardustBattle_BossHeightSet(f32 y, s16 frames) {
    StardustBossMoveView *work;

    if (stardustBattle_BossObj != NULL) {
        work = (StardustBossMoveView *)stardustBattle_ObjGetData(stardustBattle_BossObj);
        if (frames > 0) {
            work->riseTimer = frames;
            work->stepY = (y - stardustBattle_BossObj->trans.y) / frames;
        }
    }
}

// Have the boss settle when play ends.
void stardustBattle_BossStopStart(void) {
    StardustBossMoveView *work;

    if (stardustBattle_BossObj != NULL) {
        work = (StardustBossMoveView *)stardustBattle_ObjGetData(stardustBattle_BossObj);
        work->stepY = 0;
        work->riseTimer = 0;
        if (work->state != 7) {
            work->stepX = work->stepZ = 0.0f;
            work->state = 11;
        }
    }
}

// Fly the boss in front of the camera.
void stardustBattle_BossFlyStart(void) {
    StardustBossFlyView *work;
    f32 dx;
    f32 dy;
    f32 dz;

    if (stardustBattle_BossObj != NULL) {
        work = (StardustBossFlyView *)stardustBattle_ObjGetData(stardustBattle_BossObj);
        work->flyStart.x = stardustBattle_BossObj->trans.x;
        work->flyStart.y = stardustBattle_BossObj->trans.y;
        work->flyStart.z = stardustBattle_BossObj->trans.z;
        work->target.x = Center.x;
        work->target.y = 450.0f;
        work->target.z = Center.z + 200.0;
        dx = work->target.x - work->flyStart.x;
        dy = work->target.y - work->flyStart.y;
        dz = work->target.z - work->flyStart.z;
        work->flyTime = sqrtf(dx * dx + dy * dy + dz * dz) / 15.0000005960464478;
        if (work->flyTime == 0) {
            work->flyTime = 1;
        }
        work->riseTimer = 0;
        work->timer = 0;
        work->state = 13;
    }
}

// Play one of the boss's motions.
void stardustBattle_BossMotionPlay(s32 motion, s32 start, s32 end, s32 attr) {
    omObjData *obj = stardustBattle_BossObj;
    HmfModel *model;

    if (obj != NULL) {
        stardustBattle_ObjGetData(obj);
        model = &HmfModelData[obj->model[0]];
        Hu3DMotionCopy(obj->model[0], obj->motion[(s16)motion]);
        model->unk40 = (s16)start;
        model->unk48 = (s16)end;
        model->unk03 = attr;
    }
}

// Set the boss's motion speed.
void stardustBattle_BossMotionSpeedSet(f32 value) {
    omObjData *obj = stardustBattle_BossObj;
    HmfModel *model;

    if (obj != NULL) {
        stardustBattle_ObjGetData(obj);
        model = &HmfModelData[obj->model[0]];
        model->unk44 = value;
    }
}

// The boss's motion speed.
f32 stardustBattle_BossMotionSpeedGet(void) {
    omObjData *obj = stardustBattle_BossObj;
    HmfModel *model;
    f32 ret;

    if (obj != NULL) {
        stardustBattle_ObjGetData(obj);
        model = &HmfModelData[obj->model[0]];
        ret = model->unk44;
    } else {
        ret = 0.0f;
    }
    return ret;
}

// Set the boss's motion time.
void stardustBattle_BossMotionTimeSet(f32 value) {
    omObjData *obj = stardustBattle_BossObj;
    HmfModel *model;

    if (obj != NULL) {
        stardustBattle_ObjGetData(obj);
        model = &HmfModelData[obj->model[0]];
        model->unk40 = value;
    }
}

// The boss's motion time.
f32 stardustBattle_BossMotionTimeGet(void) {
    omObjData *obj = stardustBattle_BossObj;
    HmfModel *model;
    f32 ret;

    if (obj != NULL) {
        stardustBattle_ObjGetData(obj);
        model = &HmfModelData[obj->model[0]];
        ret = model->unk40;
    } else {
        ret = 0.0f;
    }
    return ret;
}

// Have the boss nod.
void stardustBattle_BossNodStart(void) {
    StardustBossBurstView *work;

    if (stardustBattle_BossObj != NULL) {
        work = (StardustBossBurstView *)stardustBattle_ObjGetData(stardustBattle_BossObj);
        work->timer = 0;
        work->state = 15;
        stardustBattle_BossMotionPlay(1, 0, 0, 2);
    }
}

// Start the boss's burst after a win.
void stardustBattle_BossBurstStart(void) {
    StardustBossBurstView *work;

    if (stardustBattle_BossObj != NULL) {
        work = (StardustBossBurstView *)stardustBattle_ObjGetData(stardustBattle_BossObj);
        work->spinSpeed = 0;
        work->timer = 0;
        work->state = 0x11;
        HuAudFXPlay(0x50B);
        work->burstPos.x = stardustBattle_BossObj->trans.x;
        work->burstPos.y = stardustBattle_BossObj->trans.y;
        work->burstPos.z = stardustBattle_BossObj->trans.z;
    }
}

// The boss's state.
s16 stardustBattle_BossStateGet(void) {
    s32 ret = 0;

    if (stardustBattle_BossObj != NULL) {
        ret = ((StardustBossBurstView *)stardustBattle_ObjGetData(stardustBattle_BossObj))->state;
    }
    return ret;
}

// Allocate the places stars are dropped at.
void stardustBattle_StarSlotsCreate(void) {
    StardustStarSlots *buffer = HuMemAllocTag(sizeof(StardustStarSlots), 31000);

    stardustBattle_StarSlots = buffer;
    buffer->slots = HuMemAllocTag(0x200, 31000);
    memset(buffer->slots, 0, 0x200);
    buffer->count = 0;
    buffer->capacity = 32;
    buffer->aimedNum = 0;
    stardustBattle_StarSlotsShuffle(32, 0);
}

// Scatter new drop places; some follow the player.
void stardustBattle_StarSlotsShuffle(s32 count, s32 active) {
    f32 angle[32];
    f32 dist[32];
    s32 order[32];
    StardustStarSlots *buf = stardustBattle_StarSlots;
    StardustSlot *slot = buf->slots;
    s32 i;
    s32 j;
    s32 a;
    s32 b;
    f32 tmpF;
    s32 tmp;

    memset(slot, 0, 32 * sizeof(StardustSlot));
    buf->count = count;
    buf->aimedNum = active;
    if (buf->count == 0) {
        return;
    }
    for (i = 0; i < buf->count; i++) {
        angle[i] = 360.0f / buf->count * i;
    }
    for (i = 0; i < buf->count * 8; i++) {
        a = rand8() % buf->count;
        b = rand8() % buf->count;
        if (a != b) {
            tmpF = angle[b];
            angle[b] = angle[a];
            angle[a] = tmpF;
        }
    }
    for (i = 0; i < buf->count; i++) {
        dist[i] = 525.0 / buf->count * i;
    }
    for (i = 0; i < buf->count * 8; i++) {
        a = rand8() % buf->count;
        b = rand8() % buf->count;
        if (a != b) {
            tmpF = dist[b];
            dist[b] = dist[a];
            dist[a] = tmpF;
        }
    }
    for (i = 0; i < buf->count; i++) {
        order[i] = i;
    }
    for (i = 0; i < buf->count * 8; i++) {
        a = rand8() % buf->count;
        b = rand8() % buf->count;
        if (a != b) {
            tmp = order[b];
            order[b] = order[a];
            order[a] = tmp;
        }
    }
    for (i = 0; i < 32; i++, slot++) {
        if (i >= buf->count) {
            slot->used = 0;
        } else {
            for (j = 0; j < buf->aimedNum; j++) {
                if (i == order[j]) {
                    slot->aimed = 1;
                    j = buf->aimedNum;
                }
            }
            slot->used = 1;
            slot->pos.x = sindf(angle[i]) * dist[i];
            slot->pos.z = cosdf(angle[i]) * dist[i];
            slot->pos.y = 0.0f;
        }
    }
}

extern Vec stardustBattle_ZeroPos;

// The position of one drop place.
Vec *stardustBattle_StarSlotGet(s16 index) {
    StardustStarSlots *buffer = stardustBattle_StarSlots;
    StardustSlot *slot;

    if (index >= 32) {
        index %= 32;
    }
    slot = &buffer->slots[index];
    if (buffer->count == 0) {
        return &stardustBattle_ZeroPos;
    }
    if (slot->used == 0) {
        index %= buffer->count;
        slot = &buffer->slots[index];
    }
    if (slot->aimed != 0) {
        slot->pos.x = D_800EC598_minigame[0]->trans.x;
        slot->pos.z = D_800EC598_minigame[0]->trans.z;
        slot->pos.y = 0.0f;
    }
    return &slot->pos;
}

// Load the falling stars.
void stardustBattle_StarsCreate(void) {
    StardustStarList *list;
    StardustStar *effect;
    s32 i;

    stardustBattle_Stars = list = HuMemAllocTag(0x10, 0x7918);
    memset(list, 0, 0x10);
    list->starModel = ModelRead3(0x620005, 0x49D);
    list->blinkModel = ModelRead3(0x620006, 0x49D);
    list->shadowModel = ModelRead3(0, 0x149D);
    list->glowAnim = ModelRead3(0x620008, 0x189D);
    list->count = 10;
    list->stars = effect = HuMemAllocTag(0x4D8, 0x7918);
    memset(effect, 0, list->count * sizeof(StardustStar));
    for (i = 0; i < list->count; i++, effect++) {
        effect->active = 0;
        if (i == 0) {
            effect->model[0] = list->starModel;
            effect->shadow[0] = Hu3DModelLink(list->starModel);
            effect->model[1] = list->blinkModel;
            effect->shadow[1] = Hu3DModelLink(list->blinkModel);
            effect->shadowModel = list->shadowModel;
        } else {
            effect->model[0] = Hu3DModelLink(list->starModel);
            effect->shadow[0] = Hu3DModelLink(list->starModel);
            effect->model[1] = Hu3DModelLink(list->blinkModel);
            effect->shadow[1] = Hu3DModelLink(list->blinkModel);
            effect->shadowModel = Hu3DModelLink(list->shadowModel);
        }
        Hu3DModelAttrChange(effect->model[0], 4, 4);
        Hu3DModelAttrChange(effect->shadow[0], 4, 4);
        Hu3DModelAttrChange(effect->model[1], 4, 4);
        Hu3DModelAttrChange(effect->shadow[1], 4, 4);
        Hu3DModelAttrChange(effect->shadowModel, 4, 4);
        Hu3DMtxRotApply(HmfModelData[effect->shadow[0]].mtx, 180.0f, 0.0f, 0.0f);
        Hu3DMtxRotApply(HmfModelData[effect->shadow[0]].mtx, 0.0f, 180.0f, 0.0f);
        Hu3DMtxRotApply(HmfModelData[effect->shadow[1]].mtx, 180.0f, 0.0f, 0.0f);
        Hu3DMtxRotApply(HmfModelData[effect->shadow[1]].mtx, 0.0f, 180.0f, 0.0f);
        effect->glowModel = ModelRead3(0x620007, 0x189D);
        Hu3DModelScaleSet(effect->glowModel, 0.75f, 0.75f, 0.75f);
        Hu3DModelVtxBufferCopy(effect->glowModel);
        effect->unk0E = 0;
        effect->curModel = 0;
        effect->bounces = 0;
        effect->glow = effect->prevGlow = 0.0f;
        effect->pitch = effect->yaw = effect->roll = 0.0f;
        effect->timer = 0;
        effect->state = 3;
        effect->unk1A = -1;
    }
    omSetStatBit(omAddObj(0x12, 0, 0, -1, stardustBattle_StarsUpdate), 0xA0);
}

extern s32 stardustBattle_LandSparkColorTbl[];
void Hu3DModelVtxBlend(s16, s16, f32);
void HuMtxIdentF(f32 *);
void Hu3DMtxRotApply(f32 *, f32, f32, f32);
s32 stardustBattle_SparkStart(Vec *pos, Vec *vel, Vec *scale, f32 speed, RGBA *color);
s32 stardustBattle_HitFxStart(Vec *, Vec *, f32, s16);

// Fall, bounce, lie, blink and fly each star.
void stardustBattle_StarsUpdate(omObjData *obj) {
    Vec pos;
    Vec scl;
    StardustStarList *list;
    StardustStar *p;
    s32 mode;
    f32 ground;
    f32 scale;
    f32 t;
    s32 i;
    s32 done;

    list = stardustBattle_Stars;
    p = list->stars;
    mode = stardustBattle_StageGet();
    if (mode == 1) {
        ground = 25.0f;
    } else {
        ground = 0.0f;
    }
    for (i = 0; i < list->count; i++, p++) {
        if (p->active == 0) {
            continue;
        }
        if (omPauseChk() + D_800D6A90_main != 0) {
            if (p->falling != 0) {
                Hu3DModelVtxBlend(p->glowModel, list->glowAnim, p->glow);
            }
            if (p->state == 3) {
                Hu3DModelAttrChange(p->model[p->curModel], 4, 0);
            }
            continue;
        }
        p->prev.x = p->pos.x;
        p->prev.y = p->pos.y;
        p->prev.z = p->pos.z;
        done = 0;
        switch (p->state) {
            case 0:
                p->pos.x += p->vel.x;
                p->pos.y += p->vel.y;
                p->pos.z += p->vel.z;
                scale = sindf(((u16)p->timer & 7) * 51.42857f) * 0.2f;
                Hu3DModelScaleSet(p->glowModel, scale + 0.75f, scale + 0.75f, scale + 0.75f);
                if (p->pos.y <= ground) {
                    t = (ground - p->pos.y) / p->vel.y;
                    scale = fabsf(t);
                    p->pos.x -= scale * p->vel.x;
                    p->pos.z -= scale * p->vel.z;
                    p->pos.y = ground;
                    pos.x = p->pos.x;
                    pos.y = p->pos.y;
                    pos.z = p->pos.z + 50.0;
                    scl.x = scl.y = scl.z = 1.2f;
                    stardustBattle_SparkStart(&pos, 0, &scl, 1.0f, &stardustBattle_LandSparkColorTbl[mode]);
                    HuAudFXPlay(0x504);
                    p->state = 2;
                    p->timer = 0;
                }
                break;
            case 1:
                scale = sindf(((u16)p->timer & 7) * 51.42857f) * 0.2f;
                Hu3DModelScaleSet(p->glowModel, scale + 1.0f, scale + 1.0f, scale + 1.0f);
                if (p->glow < 1.0f) {
                    p->glow += 0.2f;
                }
                if (p->bounces & 1) {
                    p->pos.x = p->pos.x - fabs(p->pos.y - 0.0f);
                    p->pos.y = ground;
                    if (p->bounces < 2) {
                        p->state = 2;
                        p->timer = 0;
                    }
                } else {
                    p->pos.x = p->pos.x + ((f32)(u8)(rand8() % 100) * 0.01 * 0.025f + 0.025f) * 100.0;
                    p->pos.y = ground + ((f32)(u8)(rand8() % 100) * 0.01 * 0.025f + 0.025f) * 100.0;
                }
                p->bounces--;
                break;
            case 2:
                if (p->timer >= 30) {
                    Hu3DModelAttrChange(p->model[1], 4, 0);
                    p->curModel = 1;
                    p->falling = 0;
                    p->state = 3;
                    p->timer = 0;
                    break;
                }
                scale = 1.0f - p->timer * 0.033333335f;
                if (scale < 0.0f) {
                    scale = 0.5f;
                } else {
                    scale = scale * 0.5f + 0.5f;
                }
                scale += sindf(((u16)p->timer & 7) * 51.42857f) * 0.2f;
                Hu3DModelScaleSet(p->glowModel, scale, scale, scale);
                if (p->glow < 1.0f) {
                    p->glow += 0.2f;
                }
                if (p->timer >= 15.0f) {
                    if (p->timer & 1) {
                        Hu3DModelAttrChange(p->model[0], 4, 0);
                        p->curModel = 0;
                    } else {
                        Hu3DModelAttrChange(p->model[1], 4, 0);
                        p->curModel = 1;
                    }
                }
                break;
            case 3:
                if (p->timer >= 60.0f) {
                    if (p->timer & 1) {
                        Hu3DModelAttrChange(p->model[p->curModel], 4, 4);
                    } else {
                        Hu3DModelAttrChange(p->model[p->curModel], 4, 0);
                    }
                    if (p->timer >= 90.0f) {
                        stardustBattle_StarRemove(i);
                        done = 1;
                    }
                }
                break;
            case 5:
                p->vel.y -= 2.44995f;
                p->pos.x += p->vel.x;
                p->pos.y += p->vel.y;
                p->pos.z += p->vel.z;
                if ((p->pos.y < ground && p->pos.x * p->pos.x + p->pos.z * p->pos.z < 330625.0) ||
                    (p->prev.x * p->prev.x + p->prev.z * p->prev.z < 330625.0 &&
                     p->pos.x * p->pos.x + p->pos.z * p->pos.z > 330625.0 && p->prev.y < 50.0 &&
                     p->pos.y < 50.0)) {
                    pos.x = p->pos.x;
                    pos.z = p->pos.z;
                    pos.y = 30.000002f;
                    stardustBattle_HitFxStart(&pos, NULL, 1.0f, 1);
                    stardustBattle_HitFxStart(&pos, NULL, 1.0f, 2);
                    stardustBattle_StarRemove(i);
                    done = 1;
                }
                break;
        }
        if (done) {
            continue;
        }
        Hu3DModelAttrChange(p->model[p->curModel ^ 1], 4, 4);
        Hu3DModelAttrChange(p->shadow[p->curModel ^ 1], 4, 4);
        Hu3DModelPosSet(p->model[p->curModel], p->pos.x, p->pos.y, p->pos.z);
        Hu3DModelRotSet(p->model[p->curModel], p->rot.x, p->rot.y, p->rot.z);
        if (mode != 2 || p->pos.y <= -50.0 || p->pos.x * p->pos.x + p->pos.z * p->pos.z > 275625.0) {
            Hu3DModelAttrChange(p->shadow[p->curModel], 4, 4);
        } else {
            Hu3DModelAttrChange(p->shadow[p->curModel], 4, 0);
            Hu3DModelPosSet(p->shadow[p->curModel], p->pos.x, -p->pos.y, p->pos.z);
            Hu3DModelRotSet(p->shadow[p->curModel], p->rot.x, p->rot.y, p->rot.z);
        }
        if (p->falling != 0) {
            Hu3DModelAttrChange(p->glowModel, 4, 0);
            Hu3DModelPosSet(p->glowModel, p->pos.x, p->pos.y + 34.99999940395355224609375, p->pos.z);
            p->roll += 20.0f;
            if (p->roll >= 360.0f) {
                p->yaw -= 360.0f;
            }
            Hu3DModelRotSet(p->glowModel, p->pitch + 180.0f, p->yaw, 0.0f);
            HuMtxIdentF(HmfModelData[p->glowModel].mtx);
            Hu3DMtxRotApply(HmfModelData[p->glowModel].mtx, 0.0f, p->roll, 0.0f);
            if (p->glow > 1.0f) {
                p->glow = 1.0f;
            } else if (p->glow < 0.0f) {
                p->glow = 0.0f;
            }
            if (p->glow != p->prevGlow) {
                Hu3DModelVtxBlend(p->glowModel, list->glowAnim, p->glow);
            }
            p->prevGlow = p->glow;
        } else {
            Hu3DModelAttrChange(p->glowModel, 4, 4);
        }
        if (mode != 1 && p->pos.x * p->pos.x + p->pos.z * p->pos.z < 275625.0) {
            scale = 1.0 - p->pos.y * 0.001;
            if (scale < 0.2f) {
                scale = 0.2f;
            }
            Hu3DModelAttrChange(p->shadowModel, 4, 0);
            Hu3DModelPosSet(p->shadowModel, p->pos.x, 0.0f, p->pos.z);
            Hu3DModelScaleSet(p->shadowModel, scale * 0.8f, 1.0f, scale * 0.8f);
        } else {
            Hu3DModelAttrChange(p->shadowModel, 4, 4);
        }
        if (p->pos.y < -1000.0) {
            stardustBattle_StarRemove(i);
        }
        p->timer++;
    }
}

// Use a free star and send it falling toward a point.
s16 stardustBattle_StarLaunch(Vec *pos, Vec *target, f32 speed) {
    StardustStarList *list;
    StardustStar *p;
    s32 i;
    s32 n;
    f32 y;
    f32 rate;

    if (stardustBattle_Stars == NULL) {
        return -1;
    }
    list = stardustBattle_Stars;
    p = list->stars;
    for (i = 0; i < list->count; i++, p++) {
        if (p->active != 0) {
            continue;
        }
        p->active = 1;
        Hu3DModelAttrChange(p->model[0], 4, 0);
        Hu3DModelAttrChange(p->glowModel, 4, 0);
        p->state = 0;
        p->timer = 0;
        p->falling = 1;
        p->unk0E = 0;
        p->curModel = 0;
        p->bounces = 4;
        p->glow = p->prevGlow = 0.0f;
        p->pos.x = pos->x;
        p->pos.y = pos->y;
        p->pos.z = pos->z;
        p->target.x = target->x;
        p->target.y = target->y;
        p->target.z = target->z;
        p->vel.y = speed;
        y = p->pos.y;
        rate = speed;
        for (n = 0; n < 256; n++) {
            y += rate;
            if (y < 0.0f) {
                break;
            }
        }
        if (n != 0) {
            rate = 1.0f / n;
        } else {
            rate = 1.0f;
        }
        p->vel.x = (p->target.x - p->pos.x) * rate;
        p->vel.z = (p->target.z - p->pos.z) * rate;
        p->pitch = atan2df(p->vel.x * p->vel.x + p->vel.z * p->vel.z, -(p->vel.y * p->vel.y));
        p->yaw = atan2df(p->vel.x, p->vel.z);
        p->roll = 0.0f;
        p->rot.x = p->rot.y = p->rot.z = 0.0f;
        p->prev.x = p->pos.x;
        p->prev.y = p->pos.y;
        p->prev.z = p->pos.z;
        p->heading = atan2df(p->vel.x, p->vel.z);
        Hu3DModelPosSet(p->model[0], p->pos.x, p->pos.y, p->pos.z);
        Hu3DModelPosSet(p->shadow[0], p->pos.x, -p->pos.y, p->pos.z);
        Hu3DModelPosSet(p->shadowModel, p->pos.x, 0.0f, p->pos.z);
        HuMtxIdentF(HmfModelData[p->model[0]].mtx);
        HuMtxIdentF(HmfModelData[p->model[1]].mtx);
        Hu3DModelPosSet(p->glowModel, p->pos.x, p->pos.y + 34.99999940395355224609375, p->pos.z);
        Hu3DModelScaleSet(p->glowModel, 0.75f, 0.75f, 0.75f);
        Hu3DModelVtxBlend(p->glowModel, list->glowAnim, p->glow);
        Hu3DModelRotSet(p->glowModel, p->pitch + 180.0f, p->yaw, 0.0f);
        HuMtxIdentF(HmfModelData[p->glowModel].mtx);
        Hu3DMtxRotApply(HmfModelData[p->glowModel].mtx, 0.0f, p->roll, 0.0f);
        return i;
    }
    return -1;
}

// Drop a star from high up onto a point.
s16 stardustBattle_StarDrop(Vec *pos, f32 speed) {
    Vec target;

    target.x = pos->x + 400.0;
    target.z = pos->z + (0.5 - (f32)(u8)(rand8() % 100) * 0.01) * 100.0 * 5.0;
    target.y = pos->y + 600.0;
    return stardustBattle_StarLaunch(&target, pos, speed);
}

// Hide a star and free it.
void stardustBattle_StarRemove(s16 index) {
    StardustStarModelsView *e;

    if (index < stardustBattle_Stars->count) {
        e = (StardustStarModelsView *)&stardustBattle_Stars->stars[index];
        if (e->active != 0) {
            e->active = 0;
            e->pos.x = e->rot.x = e->velX = 0.0f;
            Hu3DModelAttrChange(e->model[0], 4, 4);
            Hu3DModelAttrChange(e->model[1], 4, 4);
            Hu3DModelAttrChange(e->model[2], 4, 4);
            Hu3DModelAttrChange(e->model[3], 4, 4);
            Hu3DModelAttrChange(e->model[4], 4, 4);
            Hu3DModelAttrChange(e->model[5], 4, 4);
        }
    }
}

// Pick up the nearest lying star in front of the player.
s16 stardustBattle_StarGrab(omObjData *obj) {
    StardustStar *effect;
    StardustCharaWork *work;
    StardustStarList *list;
    f32 range;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 angle;
    s32 count;
    s32 i;
    s32 j;

    if (stardustBattle_Stars == NULL) {
        return -1;
    }
    list = stardustBattle_Stars;
    effect = list->stars;
    work = obj->data;
    memset(stardustBattle_GrabList, 0, 0x50);
    count = 0;
    range = work->radius + 50.0 + 50.0;
    range *= range;
    for (i = 0; i < list->count; i++, effect++) {
        if (effect->active != 0 && effect->state == 3) {
            dx = effect->pos.x - obj->trans.x;
            dz = effect->pos.z - obj->trans.z;
            dist = dx * dx + dz * dz;
            angle = atan2df(dx, dz);
            if (dist < range && fabs(stardustBattle_AngleDiff(angle, work->rotY)) < 40.0) {
                stardustBattle_GrabList[count].index = i;
                stardustBattle_GrabList[count].dist = dist;
                count++;
            }
        }
    }
    if (count <= 0) {
        return -1;
    }
    if (count == 1) {
        effect = &list->stars[stardustBattle_GrabList[0].index];
    } else {
        for (i = 0; i < count - 1; i++) {
            for (j = i + 1; j < count; j++) {
                if (stardustBattle_GrabList[i].dist > stardustBattle_GrabList[j].dist) {
                    stardustBattle_GrabSwap = stardustBattle_GrabList[i];
                    stardustBattle_GrabList[i] = stardustBattle_GrabList[j];
                    stardustBattle_GrabList[j] = stardustBattle_GrabSwap;
                }
            }
        }
        effect = &list->stars[stardustBattle_GrabList[0].index];
    }
    if (effect->active != 0) {
        Hu3DModelAttrChange(effect->model[effect->curModel], 4, 0);
        effect->grabPos.x = effect->pos.x;
        effect->grabPos.y = effect->pos.y;
        effect->grabPos.z = effect->pos.z;
        HuAudFXPlay(0x507);
        effect->state = 4;
        effect->timer = 0;
    }
    return stardustBattle_GrabList[0].index;
}

// A star in use, or NULL.
StardustStar *stardustBattle_StarGet(s16 index) {
    StardustStarList *list = stardustBattle_Stars;
    StardustStar *effect;

    if (index >= list->count) {
        return NULL;
    }
    effect = &list->stars[index];
    return effect->active ? effect : NULL;
}

// Throw a held star.
void stardustBattle_StarThrow(s16 index) {
    StardustStar *effect;

    if (index < stardustBattle_Stars->count) {
        effect = &stardustBattle_Stars->stars[index];
        if (effect->active != 0) {
            if (effect->state == 4) {
                effect->state = 5;
                effect->timer = 0;
                guMtxIdentF((void *)HmfModelData[effect->model[effect->curModel]].mtx);
                CharFXPlayPlayer(0xAF, 0);
                effect->vel.x = sindf(effect->rot.y) * 31.9999992847442627;
                effect->vel.z = cosdf(effect->rot.y) * 31.9999992847442627;
                effect->vel.y = 10.0f;
            } else {
                stardustBattle_StarRemove(index);
            }
        }
    }
}

// Set a star's position.
void stardustBattle_StarPosSet(s16 index, f32 x, f32 y, f32 z) {
    StardustStar *effect;

    if (index < stardustBattle_Stars->count) {
        effect = &stardustBattle_Stars->stars[index];
        if (effect->active != 0) {
            effect->pos.x = x;
            effect->pos.y = y;
            effect->pos.z = z;
        }
    }
}

// Set a star's rotation.
void stardustBattle_StarRotSet(s16 index, f32 x, f32 y, f32 z) {
    StardustStar *effect;

    if (index < stardustBattle_Stars->count) {
        effect = &stardustBattle_Stars->stars[index];
        if (effect->active != 0) {
            effect->rot.x = x;
            effect->rot.y = y;
            effect->rot.z = z;
        }
    }
}

// Falling stars and the boss against the player, or thrown stars against the boss.
s16 stardustBattle_StarHitCheck(omObjData *obj, s16 mode, Vec *out) {
    Vec pos;
    Vec rot;
    Vec vel;
    StardustStar *p;
    StardustCharaWork *chara;
    f32 radius;
    f32 radiusSq;
    f32 distSq;
    f32 height;
    f32 dx;
    f32 dy;
    f32 dz;
    StardustStarList *list;
    s32 i;

    if (stardustBattle_Stars == NULL) {
        return -1;
    }
    if (stardustBattle_BossObj == NULL) {
        return -1;
    }
    list = stardustBattle_Stars;
    p = list->stars;
    chara = obj->data;
    if (mode == 0) {
        radius = (chara->radius + 50.0) * 0.7f;
        height = chara->height;
    } else {
        radius = 135.0f;
        height = 150.0f;
    }
    radiusSq = radius * radius;
    for (i = 0; i < list->count; i++, p++) {
        if (p->active == 0) {
            continue;
        }
        if (mode == 0) {
            if (p->state == 3) {
                continue;
            }
            if (p->falling == 0) {
                continue;
            }
            dy = p->pos.y - obj->trans.y;
        } else {
            if (p->falling != 0) {
                continue;
            }
            if (p->state != 5) {
                continue;
            }
            dy = p->pos.y + 34.99999940395355224609375 - obj->trans.y;
        }
        dx = p->pos.x - obj->trans.x;
        dz = p->pos.z - obj->trans.z;
        if (fabs(dx) > radius) {
            continue;
        }
        if (fabs(dz) > radius) {
            continue;
        }
        distSq = dx * dx + dz * dz;
        if (distSq < radiusSq) {
            if ((dy > -50.0) & (dy < height)) {
                if (mode == 0) {
                    pos.x = (p->pos.x + obj->trans.x) * 0.5f;
                    pos.z = (p->pos.z + obj->trans.z) * 0.5f;
                    pos.y = (p->pos.y + 50.0 + obj->trans.y + 100.0) * 0.5;
                    stardustBattle_HitFxStart(&pos, NULL, 1.2f, 2);
                    HuAudFXPlay(0x505);
                } else {
                    pos.x = p->pos.x;
                    pos.y = p->pos.y;
                    pos.z = p->pos.z;
                    vel.x = p->vel.x;
                    vel.y = p->vel.y;
                    vel.z = p->vel.z;
                    stardustBattle_DirToAngles(&vel, &rot);
                    rot.x -= 90.0f;
                    stardustBattle_HitFxStart(&pos, &rot, 1.0f, 0);
                    out->x = p->vel.x;
                    out->y = p->vel.y;
                    out->z = p->vel.z;
                    HuAudFXPlay(0x506);
                    stardustBattle_StarRemove(i);
                }
                return i;
            }
        }
    }
    if (mode == 0) {
        dx = stardustBattle_BossObj->trans.x - obj->trans.x;
        dz = stardustBattle_BossObj->trans.z - obj->trans.z;
        dy = stardustBattle_BossObj->trans.y + 34.99999940395355224609375 - obj->trans.y;
        radius = (chara->radius + 0.85f * 100.0) * 0.7f;
        distSq = dx * dx + dz * dz;
        radiusSq = radius * radius;
        if (distSq < radiusSq) {
            if ((dy > -150.0) & (dy < height)) {
                pos.x = (stardustBattle_BossObj->trans.x + obj->trans.x) * 0.5f;
                pos.z = (stardustBattle_BossObj->trans.z + obj->trans.z) * 0.5f;
                pos.y = (stardustBattle_BossObj->trans.y + 100.0 + obj->trans.y + 100.0) * 0.5;
                rot.x = 90.0f;
                rot.y = atan2df(dx, dz);
                rot.z = 0.0f;
                stardustBattle_HitFxStart(&pos, &rot, 1.0f, 1);
                return 0xFF;
            }
        }
    }
    return -1;
}

// Push the player out of lying stars and the boss.
void stardustBattle_PlayerPushOut(omObjData *obj) {
    StardustStarList *list;
    StardustStar *effect;
    StardustCharaWork *work;
    f32 radius;
    f32 height;
    f32 scale;
    f32 dist;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 retry;
    s32 i;

    if (stardustBattle_Stars == NULL || stardustBattle_BossObj == NULL) {
        return;
    }
    list = stardustBattle_Stars;
    effect = list->stars;
    work = obj->data;
    radius = (work->radius + 50.0) * 0.7f;
    height = work->height * 0.7f;
    scale = radius * radius;
    retry = 16;
    for (i = 0; i < list->count; i++, effect++) {
        if (effect->active == 0) {
            continue;
        }
        if (effect->state == 4 || effect->state == 5) {
            continue;
        }
        dx = effect->pos.x - obj->trans.x;
        dy = effect->pos.y - obj->trans.y;
        dz = effect->pos.z - obj->trans.z;
        dist = dx * dx + dz * dz;
        if (dist < scale) {
            if (dy > -50.0 && dy < height) {
                dist = sqrtf(dist);
                if (dist != 0.0f) {
                    scale = radius / dist;
                } else {
                    dz = radius;
                    scale = 1.0f;
                }
                obj->trans.x = effect->pos.x - dx * scale;
                obj->trans.z = effect->pos.z - dz * scale;
                if (retry != 0) {
                    retry--;
                    effect = list->stars;
                    i = 0;
                }
            }
        }
    }
    dx = stardustBattle_BossObj->trans.x - obj->trans.x;
    dz = stardustBattle_BossObj->trans.z - obj->trans.z;
    dy = stardustBattle_BossObj->trans.y + 50.0 * 0.7f - obj->trans.y;
    dist = dx * dx + dz * dz;
    radius = (work->radius + 100.0 * 0.85f) * 0.7f;
    scale = radius * radius;
    if (dist < scale) {
        if (dy > -150.0 && dy < height) {
            dist = sqrtf(dist);
            if (dist != 0.0f) {
                scale = radius / dist;
            } else {
                dz = radius;
                dx = 0.0f;
                scale = 1.0f;
            }
            obj->trans.x = stardustBattle_BossObj->trans.x - dx * scale;
            obj->trans.z = stardustBattle_BossObj->trans.z - dz * scale;
        }
    }
}

// Puff away every star.
void stardustBattle_StarsClear(void) {
    StardustStarList *list = stardustBattle_Stars;
    StardustStar *e;
    StardustStarList *starList;
    int i;
    i = stardustBattle_Stars != 0;
    if (i) {
        do {
        } while (0);
        starList = list;
        for (e = list->stars, i = 0; i < starList->count; i++, e++) {
            if (e->active != 0) {
                Hu3DModelScaleSet(HuParticleBurstStart(stardustBattle_PuffFxNo, e->pos.x, e->pos.y, e->pos.z), 2.0f, 2.0f, 2.0f);
                stardustBattle_StarRemove(i);
            }
        }
    }
}

// Load a sprite file.
s32 stardustBattle_SpriteLoad(s32 fileNo) {
    s16 sprite;
    void *data;

    data = DataRead(fileNo);
    sprite = HuSprResRead(data);
    DataClose(data);
    return sprite & 0xFFFF;
}

// Create the time and record digits.
void stardustBattle_TimerCreate(void) {
    StardustTimer *work;
    s32 group;
    s32 i;
    s32 j;

    work = stardustBattle_Timers = HuMemAllocTag(0x28, 0x7918);
    memset(work, 0, 0x28);
    stardustBattle_TimerObj = omAddObj(0x1D, 0, 0, -1, stardustBattle_TimerUpdate);
    stardustBattle_TimerObj->work[2] = 0;
    for (i = 0; i < 2; i++, work++) {
        work->active = 1;
        work->group = -1;
        work->anim = 0;
        work->animTimer = 0;
        work->scale = work->unk_0C = 1.0f;
        work->x = work->y = 0;
        if (stardustBattle_RecordMode == 0 && i == 1) {
            work->active = 0;
            continue;
        }
        stardustBattle_SprFiles->timer[i] = stardustBattle_SpriteLoad(stardustBattle_TimerFileTbl[i]);
        group = HuSprGrpCreate(8, 0);
        work->group = group;
        for (j = 0; j < 8; j++) {
            HuSprPosSet(group, j, stardustBattle_TimerXTbl[j], stardustBattle_TimerYTbl[i]);
            HuSprResSet(group, j, stardustBattle_SprFiles->timer[i], 0);
            HuSprImageSet(group, j, 0);
            HuSprAttrSet(group, j, 0x1000);
            HuSprAnmModeSet(group, j, 0);
        }
        HuSprAttrSet(group, 0, 0x8000);
        HuSprImageSet(group, 2, 10);
        HuSprImageSet(group, 5, 11);
    }
    stardustBattle_TimerSet(0, stardustBattle_PlayTime);
    if (stardustBattle_RecordMode != 0) {
        stardustBattle_TimerSet(1, stardustBattle_RecordTime);
    }
}

// Animate and draw the digit rows.
void stardustBattle_TimerUpdate(omObjData *obj) {
    StardustTimer *work = stardustBattle_Timers;
    s32 group;
    s32 center;
    s32 i;
    s32 j;
    f32 scale;
    u8 *digits;

    if (obj->work[2] != 0) {
        obj->work[2]--;
    }
    for (i = 0; i < 2; i++, work++) {
        if (work->active != 0) {
            group = work->group;
            digits = stardustBattle_TimerDigits[i];
            switch (work->anim) {
                case 0:
                    break;
                case 1:
                    work->scale = sindf(work->animTimer / 15.0f * 180.0f) + 1.0f;
                    if (work->animTimer >= 15) {
                        work->scale = 1.0f;
                        work->anim = 0;
                    }
                    scale = work->scale;
                    center = work->x + stardustBattle_TimerXTbl[3] + 6;
                    for (j = 0; j < 8; j++) {
                        HuSprPosSet(group, j, work->x + (center + (stardustBattle_TimerXTbl[j] - center) * scale), work->y + stardustBattle_TimerYTbl[i]);
                        HuSprScaleSet(group, j, scale, scale);
                    }
                    break;
                case 2:
                    work->x -= 3;
                    for (j = 0; j < 8; j++) {
                        HuSprPosSet(group, j, work->x + stardustBattle_TimerXTbl[j], work->y + stardustBattle_TimerYTbl[i]);
                    }
                    if (work->x < -74) {
                        work->anim = 0;
                    }
                    break;
            }
            for (j = 0; j < 6; j++) {
                if (digits[j] >= 10) {
                    digits[j] = 9;
                }
                HuSprImageSet(group, stardustBattle_TimerSprNoTbl[j], digits[j]);
            }
            work->animTimer++;
        }
    }
}

// Split a frame count into minute, second and hundredth digits.
void stardustBattle_TimerSet(s16 index, s32 frames) {
    s32 time[3];
    u8 *digits = stardustBattle_TimerDigits[index];

    time[0] = time[1] = time[2] = 0;
    digits[0] = digits[1] = digits[2] = digits[3] = digits[4] = digits[5] = 0;
    while (frames >= 1800) {
        frames -= 1800;
        time[0]++;
    }
    while (frames >= 30) {
        frames -= 30;
        time[1]++;
    }
    time[2] = frames * (1.0f / 30.0f) * 99.0f;
    while (time[0] >= 10) {
        time[0] -= 10;
        digits[0]++;
    }
    digits[1] = time[0];
    while (time[1] >= 10) {
        time[1] -= 10;
        digits[2]++;
    }
    digits[3] = time[1];
    while (time[2] >= 10) {
        time[2] -= 10;
        digits[4]++;
    }
    digits[5] = time[2];
}

// Make a digit row grow and shrink.
void stardustBattle_TimerPop(s16 index) {
    stardustBattle_Timers[index].anim = 1;
    stardustBattle_Timers[index].animTimer = 0;
}

// Slide a digit row off the screen.
void stardustBattle_TimerSlideOut(s16 index) {
    stardustBattle_Timers[index].anim = 2;
    stardustBattle_Timers[index].animTimer = 0;
}

// Load the landing effect's sprites.
void stardustBattle_SparksCreate(void) {
    HuSprite_Unk84_Struct *spr;
    HmfModel *hmf;
    StardustSpark *spark;
    s16 sprite;
    s32 i;

    sprite = stardustBattle_SpriteLoad(11);
    stardustBattle_SprFiles->spark = sprite;
    spr = HuSprResGet(sprite);
    stardustBattle_SparkObj = omAddObj(30, 0, 0, -1, stardustBattle_SparksUpdate);
    stardustBattle_Sparks = spark = HuMemAllocTag(0xD0, 31000);
    for (i = 0; i < 4; i++, spark++) {
        if (i == 0) {
            spark->model = stardustBattle_SprModelCreate(spr, &stardustBattle_SparkColor);
        } else {
            spark->model = stardustBattle_SprModelCopy(spr, stardustBattle_Sparks->model, &stardustBattle_SparkColor);
        }
        spark->active = 0;
        *(u32 *)&spark->color = *(u32 *)&stardustBattle_SparkColor;
        spark->frame = spark->speed = 0.0f;
        spark->pos.x = spark->pos.y = spark->pos.z = 0.0f;
        spark->vel.x = spark->vel.y = spark->vel.z = 0.0f;
        spark->scale.x = spark->scale.y = spark->scale.z = 0.0f;
        Hu3DModelAttrChange(spark->model, 4, 4);
        hmf = &HmfModelData[spark->model];
        hmf->unk40 = 0.0f;
    }
}

// Move and animate the landing effects.
void stardustBattle_SparksUpdate(omObjData *obj) {
    HuSprite_Unk84_Struct *spr;
    StardustSpark *spark;
    HmfModel *hmf;
    s32 i;

    spr = HuSprResGet(stardustBattle_SprFiles->spark);
    spark = stardustBattle_Sparks;
    for (i = 0; i < 4; i++, spark++) {
        if (spark->active == 0) {
            continue;
        }
        hmf = &HmfModelData[spark->model];
        if (hmf->unk18 & 4) {
            continue;
        }
        spark->pos.x += spark->vel.x;
        spark->pos.y += spark->vel.y;
        spark->pos.z += spark->vel.z;
        hmf->pos.x = spark->pos.x;
        hmf->pos.y = spark->pos.y;
        hmf->pos.z = spark->pos.z;
        hmf->scale.x = spark->scale.x;
        hmf->scale.y = spark->scale.y;
        hmf->scale.z = spark->scale.z;
        stardustBattle_SprModelFrameSet(spark->model, spr, (s32)spark->frame, &spark->color);
        spark->frame += spark->speed;
        if ((s32)spark->frame >= spr->unk10) {
            spark->active = 0;
            spark->frame = 0.0f;
            hmf->unk18 |= 4;
        }
    }
}

// Start a free landing effect.
s32 stardustBattle_SparkStart(Vec *pos, Vec *vel, Vec *scale, f32 speed, RGBA *color) {
    HuSprite_Unk84_Struct *spr;
    StardustSpark *spark;
    HmfModel *model;
    s32 i;

    spr = HuSprResGet(stardustBattle_SprFiles->spark);
    for (i = 0, spark = stardustBattle_Sparks; i < 4; i++, spark++) {
        if (spark->active != 0) {
            continue;
        }
        spark->active = 1;
        model = &HmfModelData[spark->model];
        if (pos != NULL) {
            spark->pos.x = pos->x;
            spark->pos.y = pos->y;
            spark->pos.z = pos->z;
        } else {
            spark->pos.x = spark->pos.y = spark->pos.z = 0.0f;
        }
        if (vel != NULL) {
            spark->vel.x = vel->x;
            spark->vel.y = vel->y;
            spark->vel.z = vel->z;
        } else {
            spark->vel.x = spark->vel.y = spark->vel.z = 0.0f;
        }
        if (scale != NULL) {
            spark->scale.x = scale->x;
            spark->scale.y = scale->y;
            spark->scale.z = scale->z;
        } else {
            spark->scale.x = spark->scale.y = spark->scale.z = 1.0f;
        }
        spark->color = *color;
        spark->speed = speed;
        spark->frame = 0.0f;
        stardustBattle_SprModelFrameSet(spark->model, spr, 0, &spark->color);
        Hu3DModelAttrChange(spark->model, 4, 0);
        model->unk40 = 0.0f;
        model->pos.x = spark->pos.x;
        model->pos.y = spark->pos.y;
        model->pos.z = spark->pos.z;
        model->scale.x = spark->scale.x;
        model->scale.y = spark->scale.y;
        model->scale.z = spark->scale.z;
        return i;
    }
    return -1;
}

// Load the hit effect models.
void stardustBattle_HitFxCreate(void) {
    omObjData *obj;
    HmfModel *model;
    s32 count = 8;
    s32 i;
    s32 type;

    obj = stardustBattle_HitFxObj = omAddObj(0x1E, count, 0, -1, stardustBattle_HitFxUpdate);
    obj->work[0] = 0;
    obj->work[1] = 2;
    obj->work[2] = 4;
    obj->work[3] = 0xFF;
    for (i = 0, type = 0; i < count; i++) {
        if (i >= obj->work[type + 1]) {
            type++;
        }
        obj->model[i] = ModelRead(stardustBattle_HitFxFileTbl[type], stardustBattle_HitFxAttrTbl[i / 16] | 0x99);
        Hu3DModelAttrChange(obj->model[i], 4, 4);
        model = &HmfModelData[obj->model[i]];
        model->unk40 = 0.0f;
        model->unk44 = 0.0f;
        if (model->hmf->unk98 != NULL) {
            model->hmf->unk98->unk08 = 0;
        }
    }
}

// Hide hit effects that have finished.
void stardustBattle_HitFxUpdate(omObjData *obj) {
    s32 count = 8;
    s32 i;

    for (i = 0; i < count; i++) {
        HmfModel *model = &HmfModelData[obj->model[i]];

        if (!(model->unk18 & 4)) {
            if (D_800CCF58_main[model->unk02].unk02 <= model->unk40) {
                Hu3DModelAttrChange(obj->model[i], 4, 4);
                model->unk40 = 0;
                model->unk44 = 0;
                if (model->hmf->unk98 != NULL) {
                    model->hmf->unk98->unk08 = 0;
                }
            }
        }
    }
}

// Show a free hit effect of one type.
s32 stardustBattle_HitFxStart(Vec *pos, Vec *rot, f32 scale, s16 index) {
    omObjData *obj = stardustBattle_HitFxObj;
    HmfModel *model;
    s32 max = 8;
    s32 i;

    for (i = obj->work[index]; i < max && i < obj->work[index + 1]; i++) {
        model = &HmfModelData[obj->model[i]];
        if (model->unk18 & 4) {
            Hu3DModelAttrChange(obj->model[i], 4, 0);
            if (pos != NULL) {
                model->pos.x = pos->x;
                model->pos.y = pos->y;
                model->pos.z = pos->z;
            } else {
                model->pos.x = model->pos.y = model->pos.z = 0.0f;
            }
            if (rot != NULL) {
                model->rot.x = rot->x;
                model->rot.y = rot->y;
                model->rot.z = rot->z;
            } else {
                model->rot.x = model->rot.y = model->rot.z = 0.0f;
            }
            model->scale.x = model->scale.y = model->scale.z = scale;
            if (i == 0) {
                obj->trans.x = model->pos.x;
                obj->trans.y = model->pos.y;
                obj->trans.z = model->pos.z;
                obj->rot.x = model->rot.x;
                obj->rot.y = model->rot.y;
                obj->rot.z = model->rot.z;
                obj->scale.x = model->scale.x;
                obj->scale.y = model->scale.y;
                obj->scale.z = model->scale.z;
            }
            model->unk44 = 1.0f;
            return i;
        }
    }
    return -1;
}

typedef struct StardustRay {
    /* 0x00 */ s16 on;
    /* 0x02 */ s16 model;
    /* 0x04 */ s16 swayAngleX;
    /* 0x06 */ s16 swayAngleY;
    /* 0x08 */ Vec baseRot;
    /* 0x14 */ f32 swayX;
    /* 0x18 */ f32 swayY;
    /* 0x1C */ Vec curRot;
} StardustRay; // sizeof 0x28
void stardustBattle_RaysUpdate(omObjData *);
s32 stardustBattle_RayModelCreate(void);

// Create the light rays and the flash used when the boss bursts.
void stardustBattle_RaysCreate(s32 count) {
    f32 angle[16];
    StardustRay *ray;
    omObjData *obj;
    s32 i;
    s32 a;
    s32 b;
    f32 temp;
    s16 group;

    stardustBattle_Rays = HuMemAllocTag(16 * sizeof(StardustRay), 0x7918);
    ray = (StardustRay *)stardustBattle_Rays;
    stardustBattle_RaysObj = (StardustRaysObjView *)omAddObj(0x1E, 1, 0, -1, stardustBattle_RaysUpdate);
    obj = (omObjData *)stardustBattle_RaysObj;
    for (i = 0; i < 16; i++) {
        angle[i] = i * 22.5f;
    }
    for (i = 0; i < 512; i++) {
        a = rand8() & 0xF;
        b = rand8() & 0xF;
        if (a != b) {
            temp = angle[a];
            angle[a] = angle[b];
            angle[b] = temp;
        }
    }
    for (i = 0; i < 16; i++, ray++) {
        ray->model = stardustBattle_RayModelCreate();
        Hu3DModelAttrChange(ray->model, 4, 4);
        Hu3DModelScaleSet(ray->model, (f32)(u8)(rand8() % 100) * 0.01 * 1.5 + 1.0 - 0.5, 1.0f, 1.0f);
        ray->swayAngleX = (u8)(rand8() % 180);
        ray->swayAngleY = (u8)(rand8() % 180);
        ray->on = 0;
        ray->swayX = 20.0f;
        ray->swayY = 20.0f;
        ray->baseRot.x = (f32)(u8)(rand8() % 100) * 0.01 * 40.0 - 20.0;
        ray->baseRot.y = (f32)(u8)(rand8() % 100) * 0.01 * 90.0 - 45.0;
        ray->baseRot.z = angle[i] + ((f32)(u8)(rand8() % 100) * 0.01 * 10.0 - 5.0);
        ray->curRot.x = ray->curRot.y = ray->curRot.z = 0.0f;
    }
    obj->model[0] = ModelRead(0x620009, 0x1839);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    obj->scale.x = obj->scale.y = obj->scale.z = 10.0f;
    stardustBattle_SprFiles->flash = stardustBattle_SpriteLoad(0x62000B);
    group = HuSprGrpCreate(1, 0);
    obj->work[3] = group;
    HuSprResSet(group, 0, stardustBattle_SprFiles->flash, 0);
    HuSprAnmModeSet(group, 0, 0);
    HuSprImageSet(group, 0, 0);
    HuSprPosSet(group, 0, 160, 120);
    HuSprScaleSet(group, 0, 4.0f, 4.0f);
    HuSprColorAlphaSet(group, 0, 0xFF, 0xFF, 0xFF, 0);
    HuSprAttrSet(group, 0, 0x20009800);
    HuSprPriSet(group, 0, 0xFFFF);
}

// Sway the rays and fade the screen to white.
void stardustBattle_RaysUpdate(omObjData *obj) {
    StardustRay *ray = (StardustRay *)stardustBattle_Rays;
    s32 i;
    s32 alpha;

    if (ray == NULL) {
        return;
    }
    for (i = 0; i < 16; i++, ray++) {
        if (ray->on == 0) {
            continue;
        }
        ray->swayAngleX += 5.0f;
        if (ray->swayAngleX >= 360.0f) {
            ray->swayAngleX -= 360.0f;
        }
        ray->swayAngleY += 5.0f;
        if (ray->swayAngleY >= 360.0f) {
            ray->swayAngleY -= 360.0f;
        }
        ray->curRot.x = sindf(ray->swayAngleX) * ray->swayX + ray->baseRot.x;
        ray->curRot.y = sindf(ray->swayAngleX) * ray->swayY + ray->baseRot.y;
        ray->curRot.z = ray->baseRot.z;
        Hu3DModelAttrChange(ray->model, 4, 0);
        Hu3DModelPosSet(ray->model, obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelRotSet(ray->model, ray->curRot.x, ray->curRot.y, ray->curRot.z);
    }
    switch (obj->work[0]) {
        case 1:
            if (++obj->work[1] >= 90.0f) {
                obj->work[0]++;
                obj->work[1] = 0;
                obj->work[2] = 0;
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                obj->scale.x = obj->scale.y = obj->scale.z = 0.1f;
            }
            break;
        case 2:
            if (obj->scale.x < 40.0f) {
                obj->scale.x = obj->scale.y = obj->scale.z += 0.5f;
                if (obj->scale.x >= 25.0f && obj->work[2] == 0) {
                    obj->work[2] = 2;
                }
            } else {
                obj->work[0]++;
                obj->work[1] = 0;
            }
            break;
    }
    if (obj->work[2] >= 2) {
        f32 rate = obj->work[2] / 255.0f;

        alpha = obj->work[2];
        HuSprAttrReset(obj->work[3], 0, 0x8000);
        HuSprColorAlphaSet(obj->work[3], 0, 0xFF, 0xFF, 0xFF, rate * 255.0f);
        alpha += 10;
        if (alpha >= 255) {
            HuSprColorAlphaSet(obj->work[3], 0, 0xFF, 0xFF, 0xFF, 0x100);
            obj->work[2] = 1;
        } else {
            obj->work[2] = alpha;
        }
    }
}

// Set where the rays come from.
void stardustBattle_RaysPosSet(f32 x, f32 y, f32 z) {
    if (stardustBattle_RaysObj != NULL) {
        stardustBattle_RaysObj->trans.x = x;
        stardustBattle_RaysObj->trans.y = y;
        stardustBattle_RaysObj->trans.z = z;
    }
}

// Turn on a number of rays.
void stardustBattle_RaysShow(s16 count) {
    StardustRayOnView *light = stardustBattle_Rays;
    s32 i;

    if (light != NULL) {
        for (i = 0; i < 16; i++, light++) {
            if (i < count) {
                light->on = 1;
            } else {
                light->on = 0;
            }
        }
    }
}

// Start the flash.
void stardustBattle_FlashStart(void) {
    if (stardustBattle_RaysObj != NULL) {
        stardustBattle_RaysObj->state = 1;
        stardustBattle_RaysObj->timer = 0;
    }
}

// Set the opening view and add the camera move object.
void stardustBattle_CameraInit(void) {
    HuCamera *cam;
    s32 i;

    Center.x = 0.0f;
    Center.y = 126.8f;
    Center.z = -0.0f;
    CRot.x = 330.505f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 2062.0f;
    stardustBattle_CameraSave(0);
    stardustBattle_CameraSave(1);
    stardustBattle_CamMoving = 0;
    stardustBattle_CamMoveFrames = 0;
    stardustBattle_CamMoveTimer = 0;
    stardustBattle_CamEaseType = 0;
    omAddObj(0x1F, 0, 0, -1, stardustBattle_CameraMoveUpdate);
    cam = gCameraList;
    for (i = 1; i < D_800D1FF0_main; i++) {
        cam->viewports[i].vp.vscale[0] = cam->viewports[0].vp.vscale[0];
        cam->viewports[i].vp.vscale[1] = cam->viewports[0].vp.vscale[1];
        cam->viewports[i].vp.vscale[2] = cam->viewports[0].vp.vscale[2];
        cam->viewports[i].vp.vtrans[0] = cam->viewports[0].vp.vtrans[0];
        cam->viewports[i].vp.vtrans[1] = cam->viewports[0].vp.vtrans[1];
        cam->viewports[i].vp.vtrans[2] = cam->viewports[0].vp.vtrans[2];
    }
}

typedef struct StardustCamTest {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 zoom;
    /* 0x1C */ char unk1C[8];
} StardustCamTest;
extern s32 stardustBattle_CamTestMode;
extern s32 stardustBattle_CamTestTextX;
extern s32 stardustBattle_CamTestTextY;
extern s32 fontcolor;
void stardustBattle_CameraMoveTo(f32, f32, f32, f32, f32, f32, f32, s32);

// Move the camera with the first controller and print its values.
void stardustBattle_CameraDebug(void) {
    StardustCamTest cam = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    f32 speed = 1.0f;

    switch (stardustBattle_CamTestMode) {
        case 1:
            if ((u16)D_800CDA7C_main[0] & 0x8000) {
                speed = 8.0f;
            }
            if (D_800CDA7C_main[0] & 0x4000) {
                speed = 0.5f;
            }
            if (D_800D5558_main[0] & 0x1000) {
                Center.x = 0.0f;
                Center.y = 191.2f;
                Center.z = 0.2f;
                CRot.x = -14.5f;
                CRot.y = 0.0f;
                CRot.z = 0.0f;
                CZoom = 1069.0f;
            } else {
                cam.rot.x = (f32)D_800D20A1_main[0] * 0.125 * speed;
                cam.rot.y = (f32)D_800CBB6E_main[0] * 0.125 * speed;
                if (D_800CDA7C_main[0] & 0x200) {
                    cam.pos.x = speed * 2.0;
                }
                if (D_800CDA7C_main[0] & 0x100) {
                    cam.pos.x = -(speed * 2.0);
                }
                if (D_800CDA7C_main[0] & 0x800) {
                    cam.pos.z = -(speed * 2.0);
                }
                if (D_800CDA7C_main[0] & 0x400) {
                    cam.pos.z = speed * 2.0;
                }
                if (D_800CDA7C_main[0] & 0x8) {
                    cam.pos.y = speed * 2.0;
                }
                if (D_800CDA7C_main[0] & 0x4) {
                    cam.pos.y = -(speed * 2.0);
                }
                if (D_800CDA7C_main[0] & 0x1) {
                    cam.zoom = speed * 2.0;
                }
                if (D_800CDA7C_main[0] & 0x2) {
                    cam.zoom = -(speed * 2.0);
                }
                cam.pos.x += Center.x;
                cam.pos.y += Center.y;
                cam.pos.z += Center.z;
                cam.rot.x += CRot.x;
                cam.rot.y += CRot.y;
                cam.rot.z += CRot.z;
                cam.zoom += CZoom;
                stardustBattle_CameraMoveTo(cam.pos.x, cam.pos.y, cam.pos.z, cam.rot.x, cam.rot.y, cam.rot.z, cam.zoom, 1);
            }
            sprintf(D_800D5218_main, "CAMERA TEST_MODE");
            print8(stardustBattle_CamTestTextX + 20, stardustBattle_CamTestTextY + 80, D_800D5218_main);
            sprintf(D_800D5218_main, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", Center.x, Center.y, Center.z);
            print8(stardustBattle_CamTestTextX + 20, stardustBattle_CamTestTextY + 88, D_800D5218_main);
            sprintf(D_800D5218_main, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", CRot.x, CRot.y, CRot.z);
            print8(stardustBattle_CamTestTextX + 20, stardustBattle_CamTestTextY + 96, D_800D5218_main);
            sprintf(D_800D5218_main, " ZOOM   %3.3f ", CZoom);
            print8(stardustBattle_CamTestTextX + 20, stardustBattle_CamTestTextY + 104, D_800D5218_main);
            break;
        case 2:
            if ((D_800CDA7C_main[0] & 0x100) || (D_800CDA7C_main[0] & 0x1)) {
                stardustBattle_CamTestTextX++;
            }
            if (D_800CDA7C_main[0] & 0x202) {
                stardustBattle_CamTestTextX--;
            }
            if (D_800CDA7C_main[0] & 0x404) {
                stardustBattle_CamTestTextY++;
            }
            if (D_800CDA7C_main[0] & 0x808) {
                stardustBattle_CamTestTextY--;
            }
            fontcolor = 8;
            sprintf(D_800D5218_main, "CAMERA TEST_MODE ");
            print8(stardustBattle_CamTestTextX + 20, stardustBattle_CamTestTextY + 80, D_800D5218_main);
            sprintf(D_800D5218_main, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", Center.x, Center.y, Center.z);
            print8(stardustBattle_CamTestTextX + 20, stardustBattle_CamTestTextY + 88, D_800D5218_main);
            sprintf(D_800D5218_main, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", CRot.x, CRot.y, CRot.z);
            print8(stardustBattle_CamTestTextX + 20, stardustBattle_CamTestTextY + 96, D_800D5218_main);
            sprintf(D_800D5218_main, " ZOOM   %3.3f ", CZoom);
            print8(stardustBattle_CamTestTextX + 20, stardustBattle_CamTestTextY + 104, D_800D5218_main);
            break;
        case 3:
            stardustBattle_CamTestMode = 0;
            break;
    }
    if (D_800D5558_main[0] & 0x10) {
        if (stardustBattle_CamTestMode == 1) {
            osSyncPrintf("CAMERA TEST_MODE \n");
            osSyncPrintf(" CENTER X>%3.3f Y>%3.3f Z>%3.3f \n", Center.x, Center.y, Center.z);
            osSyncPrintf(" ROT    X>%3.3f Y>%3.3f Z>%3.3f \n", CRot.x, CRot.y, CRot.z);
            osSyncPrintf(" ZOOM   %3.3f \n\n", CZoom);
        }
        if (stardustBattle_CamTestMode++ > 3) {
            stardustBattle_CamTestMode = 0;
        }
    }
}

typedef struct StardustCamView {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 zoom;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
} StardustCamView; // sizeof 0x24
extern StardustCamView stardustBattle_CamViews[];

// Blend the camera from one saved view to another.
void stardustBattle_CameraMoveUpdate(omObjData *obj) {
    f32 rate = 0.0f;
    f32 t;
    f32 wave;

    if (stardustBattle_CamMoveFrames <= 0) {
        stardustBattle_CameraApply(0);
        stardustBattle_CamMoving = 0;
        return;
    }
    if (stardustBattle_CamMoveTimer == 0) {
        Center.x = stardustBattle_CamViews[0].center.x;
        Center.y = stardustBattle_CamViews[0].center.y;
        Center.z = stardustBattle_CamViews[0].center.z;
        CRot.x = stardustBattle_CamViews[0].rot.x;
        CRot.y = stardustBattle_CamViews[0].rot.y;
        CRot.z = stardustBattle_CamViews[0].rot.z;
        CZoom = stardustBattle_CamViews[0].zoom;
        if (CRot.x >= 360.0) {
            CRot.x -= 360.0;
        } else if (CRot.x < 0.0) {
            CRot.x += 360.0;
        }
        if (CRot.y >= 360.0) {
            CRot.y -= 360.0;
        } else if (CRot.y < 0.0) {
            CRot.y += 360.0;
        }
        if (CRot.z >= 360.0) {
            CRot.z -= 360.0;
        } else if (CRot.z < 0.0) {
            CRot.z += 360.0;
        }
        stardustBattle_CamMoveFrames = 0;
    } else {
        switch (stardustBattle_CamEaseType) {
            case 0:
                rate = (f32)stardustBattle_CamMoveTimer / stardustBattle_CamMoveFrames;
                break;
            case 1:
                rate = (f32)stardustBattle_CamMoveTimer / stardustBattle_CamMoveFrames;
                rate = sindf(rate * 90.0f);
                break;
            case 2:
                rate = (f32)stardustBattle_CamMoveTimer / stardustBattle_CamMoveFrames;
                rate = sindf(rate * 90.0f);
                rate = rate * rate;
                break;
            case 3:
                if (stardustBattle_CamMoveTimer >= 6) {
                    rate = (f32)(stardustBattle_CamMoveTimer - 5) / (stardustBattle_CamMoveFrames - 5);
                    rate = sindf(rate * 90.0f);
                    rate = rate * rate;
                } else {
                    rate = stardustBattle_CamBackEaseTbl[5 - stardustBattle_CamMoveTimer];
                }
                break;
            case 4:
                rate = (f32)stardustBattle_CamMoveTimer / stardustBattle_CamMoveFrames;
                t = sindf(rate * 90.0f) * 450.0f;
                wave = sindf(t) * rate;
                rate = __builtin_fabsf(wave);
                break;
            case 5:
                rate = (f32)stardustBattle_CamMoveTimer / stardustBattle_CamMoveFrames;
                t = sindf(rate * 90.0f);
                rate = t + sindf(rate * 720.0f) * 0.2f;
                break;
        }
        Center.x = stardustBattle_Lerp(rate, stardustBattle_CamViews[0].center.x, stardustBattle_CamViews[1].center.x);
        Center.y = stardustBattle_Lerp(rate, stardustBattle_CamViews[0].center.y, stardustBattle_CamViews[1].center.y);
        Center.z = stardustBattle_Lerp(rate, stardustBattle_CamViews[0].center.z, stardustBattle_CamViews[1].center.z);
        CRot.x = stardustBattle_AngleLerp(rate, stardustBattle_CamViews[0].rot.x, stardustBattle_CamViews[1].rot.x);
        CRot.y = stardustBattle_AngleLerp(rate, stardustBattle_CamViews[0].rot.y, stardustBattle_CamViews[1].rot.y);
        CRot.z = stardustBattle_AngleLerp(rate, stardustBattle_CamViews[0].rot.z, stardustBattle_CamViews[1].rot.z);
        CZoom = stardustBattle_Lerp(rate, stardustBattle_CamViews[0].zoom, stardustBattle_CamViews[1].zoom);
        if (CRot.x >= 360.0) {
            CRot.x -= 360.0;
        } else if (CRot.x < 0.0) {
            CRot.x += 360.0;
        }
        if (CRot.y >= 360.0) {
            CRot.y -= 360.0;
        } else if (CRot.y < 0.0) {
            CRot.y += 360.0;
        }
        if (CRot.z >= 360.0) {
            CRot.z -= 360.0;
        } else if (CRot.z < 0.0) {
            CRot.z += 360.0;
        }
        stardustBattle_CamMoveTimer = stardustBattle_CamMoveTimer > 0 ? stardustBattle_CamMoveTimer - 1 : stardustBattle_CamMoveTimer + 1;
    }
    stardustBattle_CamMoving = 1;
    stardustBattle_CameraApply(0);
}

// Save the camera into a view slot.
void stardustBattle_CameraSave(s32 index) {
    if (CRot.x >= 360.0) {
        CRot.x -= 360.0;
    } else if (CRot.x < 0.0) {
        CRot.x += 360.0;
    }
    if (CRot.y >= 360.0) {
        CRot.y -= 360.0;
    } else if (CRot.y < 0.0) {
        CRot.y += 360.0;
    }
    if (CRot.z >= 360.0) {
        CRot.z -= 360.0;
    } else if (CRot.z < 0.0) {
        CRot.z += 360.0;
    }
    stardustBattle_CamViews[index].center.x = Center.x;
    stardustBattle_CamViews[index].center.y = Center.y;
    stardustBattle_CamViews[index].center.z = Center.z;
    stardustBattle_CamViews[index].rot.x = CRot.x;
    stardustBattle_CamViews[index].rot.y = CRot.y;
    stardustBattle_CamViews[index].rot.z = CRot.z;
    stardustBattle_CamViews[index].zoom = CZoom;
    stardustBattle_CamViews[index].unk1C = stardustBattle_CamViews[index].unk20 = 0.0f;
}

// Move the camera over some frames; 65535 keeps a value.
void stardustBattle_CameraMoveTo(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 zoom, s32 time) {
    if (time > 0) {
        stardustBattle_CamMoveTimer = time - 1;
        stardustBattle_CamMoveFrames = time;
        if (x != 65535.0f) {
            stardustBattle_CamViews[0].center.x = x;
        } else {
            stardustBattle_CamViews[0].center.x = Center.x;
        }
        if (y != 65535.0f) {
            stardustBattle_CamViews[0].center.y = y;
        } else {
            stardustBattle_CamViews[0].center.y = Center.y;
        }
        if (z != 65535.0f) {
            stardustBattle_CamViews[0].center.z = z;
        } else {
            stardustBattle_CamViews[0].center.z = Center.z;
        }
        if (rx != 65535.0f) {
            stardustBattle_CamViews[0].rot.x = rx;
        } else {
            stardustBattle_CamViews[0].rot.x = CRot.x;
        }
        if (ry != 65535.0f) {
            stardustBattle_CamViews[0].rot.y = ry;
        } else {
            stardustBattle_CamViews[0].rot.y = CRot.y;
        }
        if (rz != 65535.0f) {
            stardustBattle_CamViews[0].rot.z = rz;
        } else {
            stardustBattle_CamViews[0].rot.z = CRot.z;
        }
        if (zoom != 65535.0f) {
            stardustBattle_CamViews[0].zoom = zoom;
        } else {
            stardustBattle_CamViews[0].zoom = CZoom;
        }
        stardustBattle_CameraSave(1);
    }
}

// Set the camera from the target, angles and distance.
void stardustBattle_CameraApply(s32 camIndex) {
    HuCamera *camera = &gCameraList[camIndex];
    f32 rx = CRot.x;
    f32 ry = CRot.y;

    camera->pos.x = Center.x + sindf(ry) * cosdf(rx) * CZoom;
    camera->pos.y = Center.y + -sindf(rx) * CZoom;
    camera->pos.z = Center.z + cosdf(ry) * cosdf(rx) * CZoom;
    camera->at.x = Center.x;
    camera->at.y = Center.y;
    camera->at.z = Center.z;
    camera->up.x = sindf(ry) * sindf(rx);
    camera->up.y = cosdf(rx);
    camera->up.z = cosdf(ry) * sindf(rx);
}

// Signed difference of two angles.
f32 stardustBattle_AngleDiff(f32 a, f32 b) {
    f32 diff;

    if (a >= 360.0f) {
        a -= 360.0f;
    } else if (a < 0.0f) {
        a += 360.0f;
    }
    if (b >= 360.0f) {
        b -= 360.0f;
    } else if (b < 0.0f) {
        b += 360.0f;
    }
    diff = a - b;
    if (diff <= -180.0f) {
        diff += 360.0f;
    } else if (diff >= 180.0f) {
        diff -= 360.0f;
    }
    return diff;
}

// Turn one angle toward another by at most a step.
f32 stardustBattle_AngleStep(f32 target, f32 angle, f32 step) {
    f32 d;
    f32 r;
    f64 t;

    if (target >= 360.0) {
        target -= 360.0;
    } else if (target < 0.0) {
        target += 360.0;
    }
    if (angle >= 360.0) {
        angle -= 360.0;
    } else if (angle < 0.0) {
        angle += 360.0;
    }
    d = target - angle + 360.0;
    while (d > 360.0f) {
        d -= 360.0f;
    }
    if (d < 180.0) {
        if (d <= step) {
            r = d;
        } else {
            r = step;
        }
    } else {
        t = 360.0 - d;
        if (t <= step) {
            r = -t;
        } else {
            r = -step;
        }
    }
    r += angle;
    if (r >= 360.0) {
        r -= 360.0;
    } else if (r < 0.0) {
        r += 360.0;
    }
    return r;
}

// Linear blend.
f32 stardustBattle_Lerp(f32 t, f32 from, f32 to) {
    return from + (t * (to - from));
}

// Blend between two angles.
f32 stardustBattle_AngleLerp(f32 t, f32 from, f32 to) {
    return stardustBattle_AngleStep(to, from, __builtin_fabsf(stardustBattle_AngleDiff(to, from) * t));
}

// Blend between two matrices.
void stardustBattle_MtxLerp(f32 *from, f32 *to, f32 *out, f32 t) {
    s32 i;

    for (i = 0; i < 16; i++) {
        out[i] = from[i] + t * (to[i] - from[i]);
    }
}

// Angle of x and y, 0 to 360 degrees.
f32 stardustBattle_Atan2Deg(f32 x, f32 y) {
    f32 angle = atan2df(y, x);

    if (angle < 0.0) {
        angle += 360.0;
    } else if (angle >= 360.0) {
        angle -= 360.0;
    }
    return angle;
}

// Pitch and yaw of a direction.
void stardustBattle_DirToAngles(Vec *dir, f32 *out) {
    f32 xz = sqrtf(dir->x * dir->x + dir->z * dir->z);

    *out++ = stardustBattle_Atan2Deg(xz, -dir->y);
    *out++ = stardustBattle_Atan2Deg(dir->z, dir->x);
    *out = 0.0f;
}

// Store a pointer in an object's work bytes.
void stardustBattle_ObjSetData(omObjData *obj, u32 data) {
    obj->work[0] = data >> 24;
    obj->work[1] = (data >> 16) & 0xFF;
    obj->work[2] = (data >> 8) & 0xFF;
    obj->work[3] = data & 0xFF;
}

// Read that pointer back.
StardustPlayerView *stardustBattle_ObjGetData(omObjData *obj) {
    StardustWorkPtr work;

    work.bytes.b0 = obj->work[0];
    work.bytes.b1 = obj->work[1];
    work.bytes.b2 = obj->work[2];
    work.bytes.b3 = obj->work[3];
    return work.ptr;
}

extern void *D_800D1358_main;
extern void *D_800D04B4_main;
extern s16 D_800CD1B0_main;
extern f32 D_800D5A00_main[][4][4];
extern s16 D_800D138A_main;
void Hu3DMotionExec(HmfData *, f32, D_800CCF58_main_Struct *, s32);
void Hu3DMotionBlendExec(HmfData *, f32, f32);
void Hu3DNodeMtxWalk(HmfData *, s16, s16);

// Matrix of a named part of a model.
void stardustBattle_ModelPartMtxGet(s16 index, char *name, Mtx *mtx) {
    HmfModel *model = &HmfModelData[index];
    HmfData *hmf = model->hmf;
    s16 part = Hu3DObjIndexGet(hmf, name);
    D_800CCF58_main_Struct *s = &D_800CCF58_main[HmfModelData[index].unk02];
    s16 buf[4];

    D_800D1358_main = mtx;
    D_800D04B4_main = buf;
    D_800CD1B0_main = 0;
    if (model->unk06 != 0xFF) {
        hmf->unk94 = (void *)&D_800CCF58_main[model->unk06];
        hmf->unkAC = model->unk58;
    } else {
        hmf->unk94 = NULL;
    }
    if (model->unk04 != 0xFF && model->unk0C != 0) {
        hmf->unk90 = (void *)&D_800CCF58_main[model->unk04];
        hmf->unkA4 = model->unk4C;
        hmf->unkA8 = (f32)model->unk0E / (f32)model->unk0C;
    } else {
        hmf->unk90 = NULL;
    }
    guMtxIdentF(D_800D5A00_main[0]);
    Hu3DMotionExec(hmf, model->unk40, s, 1);
    if (hmf->unk90 != NULL) {
        Hu3DMotionBlendExec(hmf, hmf->unkA4, hmf->unkA8);
    }
    if (hmf->unk94 != NULL) {
        Hu3DMotionExec(hmf, hmf->unkAC, (D_800CCF58_main_Struct *)hmf->unk94, 0);
    }
    D_800D138A_main = 0;
    Hu3DNodeMtxWalk(hmf, 0, part);
    if (D_800CD1B0_main >= 2) {
        osSyncPrintf("Mtx Made Over\n");
    }
}

void Hu3DMtxScaleApply(f32 *, f32, f32, f32);
void Hu3DMtxCat(f32 *, f32 *, f32 *);

// World matrix of a named part of a character.
void stardustBattle_ObjHookMtxGet(omObjData *obj, char *part, f32 *out) {
    StardustCharaWork *work = obj->data;
    f32 mtx[16];
    f32 base[16];

    HuMtxIdentF(mtx);
    Hu3DMtxTransApply((Mtx *)mtx, obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DMtxRotApply(mtx, 0.0f, work->rotY, 0.0f);
    Hu3DMtxScaleApply(mtx, obj->scale.x, obj->scale.y, obj->scale.z);
    stardustBattle_ModelPartMtxGet(obj->model[0], part, (Mtx *)base);
    Hu3DMtxCat(base, mtx, out);
}

extern Vtx_t stardustBattle_RayVtxTbl[];
void stardustBattle_RayModelDlBuild(s16, s16, s16);

typedef struct StardustDisplayLists {
    /* 0x00 */ Gfx *unk00[4];
    /* 0x10 */ void *setup;
    /* 0x14 */ void *draw;
    /* 0x18 */ void *restore;
} StardustDisplayLists; // sizeof 0x1C

// Make one light ray model.
s32 stardustBattle_RayModelCreate(void) {
    HmfData *hmf;
    Gfx *top;
    Gfx *gfx;
    Vtx_t *vtx;
    Vtx_t *src;
    s32 size;
    s32 model;
    s32 i;
    s32 j;

    top = gfx = HuMemAlloc(0x10000);
    model = Hu3DDisplayListModelCreate(0x1CC1, top, 4);
    hmf = HmfModelData[model].hmf;
    hmf->unk60->unk50 |= 0x01010000;
    HuMemFree(hmf->unk3C);
    hmf->unk3C = HuMemAllocTag(sizeof(StardustDisplayLists), D_800CDD6A_main);
    hmf->unk18 = 10;
    vtx = hmf->unk40 = HuMemAllocTag(10 * sizeof(Vtx_t), hmf->unk0E);
    for (j = 0, src = stardustBattle_RayVtxTbl; j < 10; j++, vtx++, src++) {
        *vtx = *src;
    }
    gSPDisplayList(gfx++, osVirtualToPhysical(stardustBattle_SprModelSetupDl));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, SHADE, 0, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, SHADE, 0);
    gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)top;
    hmf->unk3C->unk10 = HuMemAllocTag(size, hmf->unk0E);
    bcopy(top, hmf->unk3C->unk10, size);
    HuMemFree(top);
    top = gfx = HuMemAlloc(0x10000);
    gSPVertex(gfx++, 0x01000000, 10, 0);
    gSP1Triangle(gfx++, 0, 1, 2, 0);
    gSP1Triangle(gfx++, 1, 3, 4, 0);
    gSP1Triangle(gfx++, 2, 1, 4, 0);
    gSP1Triangle(gfx++, 2, 4, 5, 0);
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)top;
    hmf->unk3C->unk14 = HuMemAllocTag(size, hmf->unk0E);
    bcopy(top, hmf->unk3C->unk14, size);
    HuMemFree(top);
    top = gfx = HuMemAlloc(0x10000);
    gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)top;
    ((StardustDisplayLists *)hmf->unk3C)->restore = HuMemAllocTag(size, hmf->unk0E);
    bcopy(top, ((StardustDisplayLists *)hmf->unk3C)->restore, size);
    HuMemFree(top);
    for (i = 0; i < D_800D1FF0_main; i++) {
        hmf->unk3C->unk00[i + 1] = HuMemAllocTag(0x100, hmf->unk0E);
        stardustBattle_RayModelDlBuild(model, 1, i);
    }
    hmf->unk3C->unk00[0] = hmf->unk3C->unk00[D_800D2008_main + 1];
    return model;
}

// Write a ray model's display list.
void stardustBattle_RayModelDlBuild(s16 modelId, s16 count, s16 bufNo) {
    HmfData *hmf;
    Gfx *gfx;
    s16 i;
    s16 buf;

    if (bufNo != -1) {
        buf = bufNo;
    } else {
        buf = D_800D2008_main;
    }
    hmf = HmfModelData[modelId].hmf;
    gfx = (&hmf->unk3C->unk00[buf])[1];
    gDPPipeSync(gfx++);
    gSPDisplayList(gfx++, osVirtualToPhysical(hmf->unk3C->unk10));
    for (i = 0; i < count; i++) {
        gSPSegment(gfx++, 0x01, osVirtualToPhysical((u8 *)hmf->unk40 + i * 0xA0));
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->unk3C->unk14));
    }
    gSPDisplayList(gfx++, osVirtualToPhysical(hmf->unk3C->unk18));
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    hmf->unk3C->unk00[0] = hmf->unk3C->unk00[buf + 1];
}

// Make a model that shows a sprite picture.
s32 stardustBattle_SprModelCreate(HuSprite_Unk84_Struct *spr, RGBA *color) {
    HmfData *hmf;
    Gfx *buf;
    Gfx *gfx;
    s32 size;
    s32 id;
    s32 fmt;
    s32 i;

    buf = gfx = HuMemAlloc(0x10000);
    id = Hu3DDisplayListModelCreate(0x1CC1, buf, 4);
    hmf = HmfModelData[id].hmf;
    hmf->unk60->unk50 |= 0x01010000;
    HuMemFree(hmf->unk3C);
    hmf->unk3C = HuMemAllocTag(0x18, D_800CDD6A_main);
    stardustBattle_SprModelGfxBuild(spr, hmf, 1.0f, 0, 0);
    gSPDisplayList(gfx++, osVirtualToPhysical(stardustBattle_SprModelSetupDl));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_ZB_CLD_SURF, G_RM_NOOP2);
    if (spr->unk18 & 0x8000) {
        gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
    } else {
        gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    }
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)buf;
    hmf->unk3C->unk10 = HuMemAllocTag(size, hmf->unk0E);
    bcopy(buf, hmf->unk3C->unk10, size);
    HuMemFree(buf);
    buf = gfx = HuMemAlloc(0x10000);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    if (spr->unk1A >= 2) {
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        if (spr->unk18 == 4) {
            gDPLoadTLUT_pal16(gfx++, 0, spr->unk0C);
        } else {
            gDPLoadTLUT_pal256(gfx++, spr->unk0C);
        }
        gDPPipeSync(gfx++);
        fmt = 2;
    } else {
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        gDPPipeSync(gfx++);
        fmt = (spr->unk18 & 0x8000) ? 4 : 0;
    }
    switch (spr->unk18 & 0xFFF) {
        case 4:
            gDPLoadTextureBlock_4b(gfx++, 0x02000000, fmt,
                                   spr->unk00->unk04, spr->unk00->unk06, 0,
                                   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 8:
            gDPLoadTextureBlock(gfx++, 0x02000000, fmt, G_IM_SIZ_8b,
                                spr->unk00->unk04, spr->unk00->unk06, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 16:
            gDPLoadTextureBlock(gfx++, 0x02000000, fmt, G_IM_SIZ_16b,
                                spr->unk00->unk04, spr->unk00->unk06, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
    }
    gDPPipeSync(gfx++);
    gSPSegment(gfx++, 0x01, osVirtualToPhysical(hmf->unk44[0]));
    gSPVertex(gfx++, 0x01000000, 4, 0);
    gSP2Triangles(gfx++, 0, 1, 2, 0, 1, 3, 2, 0);
    gSPClearGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)buf;
    hmf->unk3C->unk14 = HuMemAllocTag(size, hmf->unk0E);
    bcopy(buf, hmf->unk3C->unk14, size);
    HuMemFree(buf);
    for (i = 0; i < D_800D1FF0_main; i++) {
        gfx = hmf->unk3C->unk00[i + 1] = HuMemAllocTag(0x100, hmf->unk0E);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x02, osVirtualToPhysical(spr->unk00->unk00));
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->unk3C->unk10));
        gDPSetPrimColor(gfx++, 0, 0, color->r, color->g, color->b, color->a);
        gDPPipeSync(gfx++);
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->unk3C->unk14));
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
    hmf->unk3C->unk00[0] = hmf->unk3C->unk00[D_800D2008_main + 1];
    return id;
}

// Make another sprite model that shares the first one's images.
s32 stardustBattle_SprModelCopy(HuSprite_Unk84_Struct *spr, u16 modelId, RGBA *color) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *src = model->hmf;
    HmfData *dst;
    Gfx *gfx;
    s32 id;
    s32 i;

    id = Hu3DDisplayListModelCreate(model->unk18, NULL, 4);
    dst = HmfModelData[id].hmf;
    dst->unk60->unk50 = src->unk60->unk50;
    HuMemFree(dst->unk3C);
    dst->unk3C = HuMemAllocTag(0x18, D_800CDD6A_main);
    dst->unk3C->unk10 = src->unk3C->unk10;
    dst->unk3C->unk14 = src->unk3C->unk14;
    for (i = 0; i < D_800D1FF0_main; i++) {
        gfx = dst->unk3C->unk00[i + 1] = HuMemAllocTag(0x100, dst->unk0E);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x02, osVirtualToPhysical(spr->unk00->unk00));
        gSPDisplayList(gfx++, osVirtualToPhysical(dst->unk3C->unk10));
        gDPSetPrimColor(gfx++, 0, 0, color->r, color->g, color->b, color->a);
        gDPPipeSync(gfx++);
        gSPDisplayList(gfx++, osVirtualToPhysical(dst->unk3C->unk14));
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
    dst->unk3C->unk00[0] = dst->unk3C->unk00[D_800D2008_main + 1];
    return id;
}

// Show one frame of a sprite model.
void stardustBattle_SprModelFrameSet(u16 modelId, HuSprite_Unk84_Struct *spr, u16 frame, RGBA *color) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *hmf = model->hmf;
    HmfModelData_Unk64_Unk3C_Struct *buf = hmf->unk3C;
    Gfx *gfx = buf->unk00[D_800D2008_main + 1];

    buf->unk00[0] = gfx;
    gDPPipeSync(&gfx[0]);
    gSPSegment(&gfx[1], 0x02, osVirtualToPhysical(spr->unk00[frame].unk00));
    gSPDisplayList(&gfx[2], osVirtualToPhysical(hmf->unk3C->unk10));
    gDPSetPrimColor(&gfx[3], 0, 0, color->r, color->g, color->b, color->a);
    gDPPipeSync(&gfx[4]);
    gSPDisplayList(&gfx[5], osVirtualToPhysical(hmf->unk3C->unk14));
    gDPPipeSync(&gfx[6]);
    gSPEndDisplayList(&gfx[7]);
}

// Build the vertices for one sprite model frame.
s32 stardustBattle_SprModelGfxBuild(HuSprite_Unk84_Struct *spr, HmfData *hmf, f32 scale, u16 x, u16 y) {
    Vtx *vtxStart;
    Vtx *vtx;
    Vtx_t *dst;
    Vtx_t *src;
    s32 tmemSize;
    s32 width;
    s32 height;
    s32 quadW;
    s32 quadH;
    s32 bytes;
    s32 strips;
    s32 texH;
    s32 stripH;
    s32 vtxCount;
    s32 i;
    s32 j;

    if (spr->unk1A >= 2) {
        tmemSize = 0x800;
    } else {
        tmemSize = 0x1000;
    }
    width = spr->unk00->unk04;
    height = spr->unk00->unk06;
    quadW = width * 100.0 * scale / 32.0;
    quadH = height * 100.0 * scale / 32.0;
    if ((spr->unk18 & 0xFFF) == 4) {
        bytes = ((width + 1) & 0xFFFE) * height * 4;
    } else {
        bytes = width * height * spr->unk18;
    }
    bytes = (bytes < 0) ? (bytes + 7) : bytes;
    bytes >>= 3;
    strips = bytes / tmemSize;
    if (strips <= 0) {
        strips = 1;
    }
    texH = height / strips;
    stripH = quadH / strips;
    vtxCount = strips * 4;
    vtxStart = vtx = HuMemAllocTag(vtxCount * sizeof(Vtx), hmf->unk0E);
    memset(vtxStart, 0, vtxCount * sizeof(Vtx));
    for (i = 0; i < strips; i++, vtx += 4) {
        vtx[0].v.ob[0] = (s32)(quadW * 0.5);
        vtx[0].v.ob[1] = (s32)(quadH * 0.5 - stripH * i);
        vtx[0].v.tc[0] = (width - 1) * 64;
        vtx[0].v.tc[1] = 0;
        vtx[1].v.ob[0] = (s32)(quadW * 0.5);
        vtx[1].v.ob[1] = (s32)(quadH * 0.5 - stripH * (i + 1));
        vtx[1].v.tc[0] = (width - 1) * 64;
        vtx[1].v.tc[1] = (texH - 1) * 64;
        vtx[2].v.ob[0] = (s32) - (quadW * 0.5);
        vtx[2].v.ob[1] = (s32)(quadH * 0.5 - stripH * i);
        vtx[2].v.tc[0] = 0;
        vtx[2].v.tc[1] = 0;
        vtx[3].v.ob[0] = (s32) - (quadW * 0.5);
        vtx[3].v.ob[1] = (s32)(quadH * 0.5 - stripH * (i + 1));
        vtx[3].v.tc[0] = 0;
        vtx[3].v.tc[1] = (texH - 1) * 64;
        for (j = 0; j < 4; j++) {
            vtx[j].v.ob[0] += x;
            vtx[j].v.ob[1] += y;
            vtx[j].v.ob[2] = 0;
            vtx[j].v.flag = 0;
            vtx[j].v.cn[3] = 0xFF;
            vtx[j].v.cn[0] = vtx[j].v.cn[1] = vtx[j].v.cn[2] = 0;
        }
    }
    vtx = vtxStart;
    for (i = 0; i < D_800D1FF0_main; i++) {
        hmf->unk44[i] = HuMemAllocTag(vtxCount * sizeof(Vtx), hmf->unk0E);
        dst = &hmf->unk44[i]->v;
        src = &vtx->v;
        for (j = 0; j < vtxCount; j++) {
            *(dst++) = *(src++);
        }
    }
    HuMemFree(vtxStart);
    return strips;
}
