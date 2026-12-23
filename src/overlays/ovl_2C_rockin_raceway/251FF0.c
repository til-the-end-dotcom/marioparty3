#include "common.h"
#include "rockinRaceway.h"

extern omObjData *rockinRaceway_CamMoveObj;
extern omObjData *rockinRaceway_CamFollowObj;

extern omObjData *rockinRaceway_CamFollowObj;
extern s16 rockinRaceway_CamPointNum;

void rockinRaceway_CameraFollowUpdate(omObjData *);

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} RGBA;
extern u8 D_800D2008_main;

typedef struct RacewayCarFrame {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 rotX;
    /* 0x10 */ f32 rotY;
    /* 0x14 */ f32 rotZ;
    /* 0x18 */ Vec scale;
    /* 0x24 */ f32 speed;
    /* 0x28 */ f32 bobAngle;
} RacewayCarFrame; // sizeof 0x2C
typedef struct RacewayFxFrame {
    /* 0x00 */ s32 attr;
    /* 0x04 */ f32 motionTime;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec rot;
    /* 0x24 */ Vec scale;
} RacewayFxFrame; // sizeof 0x30
typedef struct RacewaySparkSave {
    u16 active;
    u16 motionTime;
    s32 attr;
    f32 frame;
    f32 frameSpeed;
    Vec pos;
    Vec rot;
    Vec scale;
} RacewaySparkSave;
typedef struct RacewayFrame {
    /* 0x000 */ s32 time;
    /* 0x004 */ s32 order[4];
    /* 0x014 */ RacewayCarFrame cars[4];
    /* 0x0C4 */ RacewayFxFrame fx[12];
    /* 0x304 */ RacewaySparkSave spark[16];
} RacewayFrame; // sizeof 0x644

extern RacewayFrame *rockinRaceway_History;
extern s32 rockinRaceway_HistoryNum;
extern s32 rockinRaceway_HistoryNext;

extern s16 rockinRaceway_CamMoveTimer;
extern s16 rockinRaceway_CamMoveFrames;
extern s16 rockinRaceway_CamMoving;
void rockinRaceway_CameraSave(s32);
void rockinRaceway_CameraMoveUpdate(omObjData *);

f32 rockinRaceway_AngleStep(f32, f32, f32);

typedef struct RacewayTrack {
    /* 0x00 */ s16 no;
    /* 0x02 */ u16 pointNum;
    /* 0x04 */ f32 endDist;
    /* 0x08 */ f32 length;
    /* 0x0C */ f32 *points;
    /* 0x10 */ f32 *midPoints;
    /* 0x14 */ f32 *segLength;
    /* 0x18 */ f32 *segStart;
    /* 0x1C */ f32 *segAngle; /* 0x20 */
    u16 *cpuHint;
} RacewayTrack;
extern RacewayTrack *rockinRaceway_Tracks;

typedef union RockinRacewayColor {
    struct {
        u32 r : 8;
        u32 g : 8;
        u32 b : 8;
        u32 a : 8;
    } c;
    u32 rgba;
} RockinRacewayColor;

extern omObjData *D_800EC1C0_minigame[];
typedef struct RacewaySprFiles {
    /* 0x00 */ s16 frame;
    /* 0x02 */ s16 gauge;
    /* 0x04 */ s16 spark;
    /* 0x06 */ s16 orderFaces;
    /* 0x08 */ s16 digits;
    /* 0x0A */ s16 replay;
    /* 0x0C */ s16 timer[2];
    /* 0x10 */ s16 gaugeBack;
} RacewaySprFiles;
extern s16 rockinRaceway_RecordPopTimer;
extern RacewaySprFiles *rockinRaceway_SprFiles;
void rockinRaceway_OrderBoardUpdate(s16 *, void *, s32);

void rockinRaceway_TimeBoardUpdate(s16 *, void *, s32);

void rockinRaceway_CourseCreate(omObjData *);
extern u16 D_800EBE28_minigame;

typedef struct RacewaySfxEntry {
    /* 0x00 */ s16 sfxId;
    /* 0x02 */ s16 delay;
    /* 0x04 */ s16 kind;
    /* 0x06 */ s16 playerNo;
} RacewaySfxEntry;
extern RacewaySfxEntry *rockinRaceway_SfxQueue;

void rockinRaceway_MainUpdate(omObjData *);
void rockinRaceway_TracksInit(void);
void rockinRaceway_CourseAdd(void);
void rockinRaceway_BoostFxCreate(void);
void rockinRaceway_SparksCreate(void);
void rockinRaceway_HudSpritesLoad(void);
void rockinRaceway_TimerSpritesCreate(void);
void rockinRaceway_RacersInit(void);
void rockinRaceway_PanelsCreate(void);
void rockinRaceway_SfxQueueInit(void);
void rockinRaceway_CameraInit(void);
void rockinRaceway_HistoryInit(void);
extern s32 rockinRaceway_Flag10Set;

extern u8 D_800D1FF0_main;
extern void *HuMemAllocTag(s32 size, s16 tag);

s32 rockinRaceway_SprModelGfxBuild(HuSprite_Unk84_Struct *spr, HmfData *hmf, f32 scale, u16 x, u16 y);
extern Gfx rockinRaceway_SprModelSetupDl[];
extern s16 D_800CDD6A_main;
extern HmfModel *HmfModelData;

typedef struct RacewayPosView {
    char pad[0x58];
    f32 x;
    f32 y;
    f32 z;
} RacewayPosView;
void rockinRaceway_CameraPointAdd(Vec *, f32);

extern s16 rockinRaceway_BoostFxPaused;

extern f32 (*rockinRaceway_CamPoints)[4];

typedef struct RacewayFocus {
    /* 0x00 */ f32 center[4];
    /* 0x10 */ f32 zoom;
} RacewayFocus;
extern RacewayFocus rockinRaceway_CamFocus;

typedef struct RacewaySpark {
    u16 active;
    s16 model;
    f32 frame;
    f32 frameSpeed;
    Vec pos;
    Vec vel;
    Vec scale;
} RacewaySpark;
extern RacewaySpark *rockinRaceway_Sparks;
extern RacewaySparkSave *rockinRaceway_SparkSaves;
extern s16 rockinRaceway_SparksPaused;

extern omObjData *rockinRaceway_BoostFxObj;

typedef struct RacewayFxSave {
    s32 attr;
    f32 motionTime;
    f32 motionSpeed;
    Vec pos;
    Vec rot;
    Vec scale;
} RacewayFxSave;
extern RacewayFxSave *rockinRaceway_BoostFxSaves;

typedef struct RacewayRacer {
    /* 0x00 */ u16 no;
    /* 0x02 */ u16 state;
    /* 0x04 */ s16 sfxNoA;
    /* 0x06 */ s16 sfxNoB;
    /* 0x08 */ u16 stepCount;
    /* 0x0A */ u16 playerNo;
    /* 0x0C */ u16 pad;
    /* 0x0E */ s16 chr;
    /* 0x10 */ u16 isCpu; /* 0x12 */
    u16 difficulty;
    /* 0x14 */ u16 cpuRestAt;
    /* 0x16 */ s16 cpuRest;
    /* 0x18 */ u16 cpuHold;
    /* 0x1A */ u16 cpuPress;
    /* 0x1C */ u16 rank;
    /* 0x1E */ u16 button;
    /* 0x20 */ u16 boostTimer;
    /* 0x22 */ char unk22[2];
    /* 0x24 */ f32 bobAngle;
    /* 0x28 */ f32 stamina;
    /* 0x2C */ char unk2C[2];
    /* 0x2E */ u16 lane;
    /* 0x30 */ f32 laneStart;
    /* 0x34 */ u32 frame;
    /* 0x38 */ f32 speed;
    /* 0x3C */ f32 tilt;
    /* 0x40 */ f32 spinAngle;
    /* 0x44 */ f32 dist;
    /* 0x48 */ f32 frontDist;
    /* 0x4C */ u16 segment;
    /* 0x4E */ char unk4E[2];
    /* 0x50 */ f32 ratio;
    /* 0x54 */ f32 noseLength;
    /* 0x58 */ Vec pos;
    /* 0x64 */ Vec rot;
} RacewayRacer;
void rockinRaceway_GaugeSet(s16, s16, u16);
extern s32 rockinRaceway_StateFrame;
extern s32 rockinRaceway_State;
extern s32 rockinRaceway_StateStep;
extern RacewayRacer *rockinRaceway_Racers;
extern s16 rockinRaceway_ReplaySprGrp;

extern s16 rockinRaceway_LoopSfxNo;
extern s16 rockinRaceway_LoopSfxDelay;

typedef struct RacewayCamStart {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 zoom;
} RacewayCamStart;
extern RacewayCamStart rockinRaceway_StartView;
extern s16 rockinRaceway_CamEaseType;

void rockinRaceway_BoostFxUpdate(omObjData *obj);

void rockinRaceway_SprModelFrameSet(u16 modelId, HuSprite_Unk84_Struct *spr, u16 frame, RGBA *color);
extern RGBA rockinRaceway_SparkColor;

s32 rockinRaceway_SpriteLoad(s32 fileNo);
s32 rockinRaceway_SprModelCreate(HuSprite_Unk84_Struct *spr, RGBA *color);
s32 rockinRaceway_SprModelCopy(HuSprite_Unk84_Struct *spr, u16 modelId, RGBA *color);
void rockinRaceway_SparksUpdate(omObjData *obj);
extern omObjData *rockinRaceway_SparkObj;

f32 rockinRaceway_AngleDiff(f32 a, f32 b);
typedef struct RacewaySpinState {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ s16 state;
    /* 0x04 */ char unk04[0x20];
    /* 0x24 */ s32 bobAngle;
    /* 0x28 */ f32 stamina;
    /* 0x2C */ char unk2C[8];
    /* 0x34 */ u32 frame;
    /* 0x38 */ f32 speed;
    /* 0x3C */ char unk3C[4];
    /* 0x40 */ f32 spinAngle;
    /* 0x44 */ char unk44[0x14];
    /* 0x58 */ Vec pos;
    /* 0x64 */ char unk64[4];
    /* 0x68 */ f32 yaw;
} RacewaySpinState;
void rockinRaceway_RacerSpark(RacewaySpinState *state);

s32 rockinRaceway_SparkStart(Vec *pos, Vec *vel, Vec *scale, f32 speed);

typedef struct RacewayRankView {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ u16 rank;
    /* 0x1E */ char unk1E[0x10];
    /* 0x2E */ u16 lane;
    /* 0x30 */ char unk30[0x1C];
    /* 0x4C */ u16 segment;
    /* 0x4E */ char unk4E[6];
    /* 0x54 */ f32 noseLength;
} RacewayRankView;
u32 rockinRaceway_ObjGetData(omObjData *);
extern omObjData *D_800EC598_minigame[];
extern s32 rockinRaceway_FinishSegTbl[];

extern s32 rockinRaceway_FrameCount;
extern s32 D_80111AD4_rockin_raceway;
extern s16 rockinRaceway_RaceOn;
extern s32 rockinRaceway_RaceTime;
extern s32 rockinRaceway_RecordTime;
extern s32 rockinRaceway_TimeLeft;
extern s16 rockinRaceway_NewRecord;
extern s16 rockinRaceway_CloseFinish;
s32 omCameraViewAdd(void);
void rockinRaceway_MainCreate(omObjData *obj);
extern s16 D_800EC280_minigame;
extern s16 D_800EC1B8_minigame;
extern omObjData *rockinRaceway_MainObj;
extern const s16 rockinRaceway_StartText[];
extern const s16 rockinRaceway_FinishText[];

typedef struct RacewayPanel {
    /* 0x00 */ u16 active;
    /* 0x02 */ s16 model0;
    /* 0x04 */ s16 model1;
    /* 0x06 */ u16 toggleTimer;
    /* 0x08 */ u16 togglePeriod;
    /* 0x0A */ u16 kind;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec vel;
} RacewayPanel;
extern RacewayPanel *rockinRaceway_Panels;

typedef struct RacewayVtxQuad {
    /* 0x00 */ u8 data[0x40];
} RacewayVtxQuad; // sizeof 0x40

s32 rockinRaceway_SfxQueueAdd(s32 sfxId, s32 delay, s32 kind, s32 playerNo);
void rockinRaceway_BoostFxStart(f32 x, f32 y, f32 z);

extern u8 D_800D6A90_main;
void rockinRaceway_PanelsCheck(void);

extern u16 rockinRaceway_TrackPanelPointTbl[][2];
f32 rockinRaceway_TrackPosGet(u16 track, f32 start, f32 dist, f32 step, s16 *index, f32 *ratio, Vec *pos, f32 *rot);
s32 rockinRaceway_PanelAdd(Vec *pos, s32 hasVel, u16 togglePeriod);
void rockinRaceway_PanelsUpdate(omObjData *obj);

typedef struct RacewayAfterImage {
    /* 0x00 */ s16 holdTime;
    /* 0x02 */ s16 saved;
    /* 0x04 */ Vec trans;
    /* 0x10 */ Vec rot;
    /* 0x1C */ Vec scale;
} RacewayAfterImage; // sizeof 0x28
typedef struct RacewayAfterImages {
    /* 0x00 */ RacewayAfterImage entry[4];
} RacewayAfterImages; // sizeof 0xA0
extern RacewayAfterImages *rockinRaceway_AfterImages;

extern RacewayVtxQuad rockinRaceway_OrderBoardQuad;
extern RacewayVtxQuad rockinRaceway_TimeBoardQuad;
extern s32 rockinRaceway_BoardNumbers[];
extern RGBA rockinRaceway_BoardColor;
s32 rockinRaceway_SprQuadModelCreate(HuSprite_Unk84_Struct *spr, RacewayVtxQuad *quad);
void rockinRaceway_CourseUpdate(void);

void rockinRaceway_CameraFocusCalc(void);
void rockinRaceway_CameraApply(s32 camIndex);
void rockinRaceway_ScreenPosGet(s32 cam, Vec *pos, f32 *screen, f32 *ratio);

extern u16 rockinRaceway_LanePlayerTbl[][2];
extern s32 rockinRaceway_LaneTakenTbl[];
extern f32 rockinRaceway_ShortestTrack;
void rockinRaceway_GaugeCreate(s16 track, s16 chr);
void rockinRaceway_ObjSetData(omObjData *obj, u32 data);
void rockinRaceway_RacerCreate(omObjData *obj);

extern f32 rockinRaceway_CpuSpeedTbl[][2];
extern s32 rockinRaceway_CpuPressFramesTbl[];
s32 rockinRaceway_TrackCpuHintGet(u16 track, u16 index);

extern s16 rockinRaceway_TimeDigitXTbl[];
extern s32 rockinRaceway_TimeSprNoTbl[];
typedef struct RacewayTime {
    /* 0x00 */ s32 min[2];
    /* 0x08 */ s32 sec[2];
    /* 0x10 */ s32 frac[2];
} RacewayTime; // sizeof 0x18
extern RacewayTime rockinRaceway_TimeDigits[];
extern s16 rockinRaceway_TimeSprGrps[];

f32 rockinRaceway_AngleLerp(f32 t, f32 from, f32 to);
void rockinRaceway_BezierVec(f32 t, f32 *p0, f32 *p1, f32 *p2, f32 *out);

typedef union RacewayMtx {
    Mtx m;
    struct {
        u16 i[4][4];
        u16 f[4][4];
    } s;
} RacewayMtx;
#define RR_FIX(m, r, c) ((s32)(((m).s.i[r][c] << 16) | (m).s.f[r][c]) >> 16)
extern s16 D_800D418E_main;
void HuMtxTrans(Mtx *m, f32 x, f32 y, f32 z);
void guMtxCatL(Mtx *m, Mtx *n, Mtx *res);

f32 rockinRaceway_Bezier(f32 t, f32 p0, f32 p1, f32 p2);

extern s32 rockinRaceway_ReplayFrameNo;
extern s32 rockinRaceway_ReplaySubFrame;
extern s16 rockinRaceway_ReplayOn;
void rockinRaceway_OrderBoardSet(s32 order);
void rockinRaceway_TimeBoardSet(s32 times);
void rockinRaceway_TimeSplit(s32 *times);
RacewayFrame *rockinRaceway_HistoryGet(s32 index);
f32 rockinRaceway_Lerp(f32 t, f32 from, f32 to);

// Overlay entry point: set up the object manager, camera, lights and the record time.
void rockinRaceway_OvlEntry(void) {
    u8 cam;

    Hu3DAnimInit(0x32);
    omInitObjMan(0x32, 0);
    omSysObjInit();
    HmfSprInit(0x40);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    HmfLightColorSet(0, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, 67.0f, 16.0f, 98.0f);
    HmfLightColorSet(2, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(2, 1.0f, 50.0f, -108.0f);
    HmfLightMaxSet(2);
    omCameraInit(1);
    cam = omCameraViewAdd();
    ScissorSet(cam, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cam, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 6000.0f);
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    D_800EC1B8_minigame = 0;
    rockinRaceway_FrameCount = 0;
    rockinRaceway_StateFrame = 0;
    D_80111AD4_rockin_raceway = 0;
    rockinRaceway_State = 0;
    rockinRaceway_StateStep = 0;
    rockinRaceway_RaceOn = 0;
    rockinRaceway_LoopSfxNo = -1;
    rockinRaceway_LoopSfxDelay = -1;
    rockinRaceway_NewRecord = 0;
    rockinRaceway_CloseFinish = 0;
    rockinRaceway_RaceTime = 0;
    rockinRaceway_TimeLeft = 5400;
    rockinRaceway_RecordTime = (u16)GWMgRecordGet(3);
    if (rockinRaceway_RecordTime == 0) {
        rockinRaceway_RecordTime = 9000;
    }
    rockinRaceway_CamMoveObj = NULL;
    rockinRaceway_CamFollowObj = NULL;
    rockinRaceway_SprFiles = HuMemAllocTag(0x40, 0x7918);
    rockinRaceway_MainObj = omAddObj(0x20, 0, 0, -1, rockinRaceway_MainCreate);
    GMesPreload(rockinRaceway_StartText, 1);
    GMesPreload(rockinRaceway_FinishText, 1);
}

// Set up every part of the race.
void rockinRaceway_MainCreate(omObjData *obj) {
    obj->func = rockinRaceway_MainUpdate;
    rockinRaceway_TracksInit();
    rockinRaceway_CourseAdd();
    rockinRaceway_BoostFxCreate();
    rockinRaceway_SparksCreate();
    rockinRaceway_HudSpritesLoad();
    rockinRaceway_TimerSpritesCreate();
    rockinRaceway_RacersInit();
    rockinRaceway_PanelsCreate();
    rockinRaceway_SfxQueueInit();
    rockinRaceway_CameraInit();
    rockinRaceway_HistoryInit();
    if (_CheckFlag(10)) {
        rockinRaceway_Flag10Set = 1;
    }
}

const s16 rockinRaceway_StartText[] = { -32142, -32141, -32160, -32143, -32141, 0 };

const s16 rockinRaceway_FinishText[] = { -32155, -32152, -32147, -32152, -32142, -32153, 0, 0, 0, 0 };

typedef struct RacewayCamParam {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 rotX;
    /* 0x10 */ f32 rotY;
    /* 0x14 */ f32 rotZ;
    /* 0x18 */ f32 zoom;
} RacewayCamParam; // sizeof 0x1C
typedef struct RacewayPlayerView {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ u16 state;
    /* 0x04 */ s16 sfxNoA;
    /* 0x06 */ s16 sfxNoB;
    /* 0x08 */ char unk08[2];
    /* 0x0A */ u16 playerNo;
    /* 0x0C */ u16 pad;
    /* 0x0E */ u16 chr;
    /* 0x10 */ char unk10[0xC];
    /* 0x1C */ u16 rank;
    /* 0x1E */ u16 button;
    /* 0x20 */ char unk20[8];
    /* 0x28 */ f32 stamina;
    /* 0x2C */ char unk2C[0xC];
    /* 0x38 */ f32 speed;
    /* 0x3C */ char unk3C[0xC];
    /* 0x48 */ f32 frontDist;
} RacewayPlayerView;
typedef struct RacewayMesWin {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ char unk08[0x6C];
} RacewayMesWin; // sizeof 0x74
extern RacewayMesWin D_800CD360_main[];
extern RacewayCamParam rockinRaceway_OpeningView1;
extern RacewayCamParam rockinRaceway_OpeningView2;
extern RacewayCamParam rockinRaceway_OpeningView3;
extern RacewayCamParam rockinRaceway_OpeningView4;
extern RacewayCamParam rockinRaceway_FinishView;
extern RacewayCamParam rockinRaceway_ReplayView;
extern f32 rockinRaceway_ReplayEndZoom;
extern s32 rockinRaceway_PrevState;
extern u16 rockinRaceway_RecordTimeLow;
extern s32 rockinRaceway_RaceOrder[];
extern s16 rockinRaceway_Winner;
extern s16 rockinRaceway_ReplayOn;
extern s16 rockinRaceway_RecordPopTimer;
void rockinRaceway_ExitCheck();
void rockinRaceway_AfterImageSave(s32, s32);
void rockinRaceway_RanksUpdate(s32 *);
s32 rockinRaceway_WinnerGet(void);
void rockinRaceway_BoostFxPause(void);
void rockinRaceway_BoostFxResume(void);
void rockinRaceway_SparksPause(void);
void rockinRaceway_SparksResume(void);
void rockinRaceway_OrderBoardSet(s32);
void rockinRaceway_TimeBoardSet(s32);
void rockinRaceway_TimerSpritesUpdate(void);
void rockinRaceway_TimeSplit(s32 *);
void rockinRaceway_CameraMoveTo(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 zoom, s32 time);
void rockinRaceway_CameraMoveStop(void);
void rockinRaceway_CameraMoveStart(void);
void rockinRaceway_CameraFollowCreate(void);
void rockinRaceway_CameraFollowStop(void);
void rockinRaceway_CameraFollowStart(void);
void rockinRaceway_HistoryRecord(void);
void rockinRaceway_ReplayShow(s32);
void rockinRaceway_ReplayAdjust(s32);
void rockinRaceway_SfxQueueUpdate(void);
f32 rockinRaceway_Lerp(f32, f32, f32);
void rockinRaceway_ExitOverlay(void);
#define RR_PLAYER(o) ((RacewayPlayerView *)rockinRaceway_ObjGetData(o))
#define RR_CAM(p, n) rockinRaceway_CameraMoveTo((p).x, (p).y, (p).z, (p).rotX, (p).rotY, (p).rotZ, (p).zoom, n)

// The game's sequence: opening, race, finish, close-finish replay and results.
void rockinRaceway_MainUpdate(omObjData *obj) {
    s32 rec[2];
    f32 t;
    omObjData *o1;
    omObjData *o2;
    RacewayPlayerView *p1;
    RacewayPlayerView *p2;
    s32 i;
    s16 mes;

    rec[0] = 0;
    rec[1] = 0;
    rockinRaceway_ExitCheck();
    rockinRaceway_SfxQueueUpdate();
    if (rockinRaceway_LoopSfxDelay >= 0 && --rockinRaceway_LoopSfxDelay == 0) {
        rockinRaceway_LoopSfxNo = HuAudFXPlay(0x470);
        HuAudFXVolSet(rockinRaceway_LoopSfxNo, 0x40);
        HuAudFXPitchSet(rockinRaceway_LoopSfxNo, 0);
        rockinRaceway_LoopSfxDelay = -1;
    }
    switch (rockinRaceway_State) {
        case 0:
            rockinRaceway_State = 1;
            rockinRaceway_StateStep = 0;
            break;
        case 1:
            switch (rockinRaceway_StateStep) {
                case 0:
                    HuAudFXPlay(0x46F);
                    RR_CAM(rockinRaceway_OpeningView1, 19);
                    rockinRaceway_CamEaseType = 0;
                    rockinRaceway_StateStep++;
                    break;
                case 2:
                    RR_CAM(rockinRaceway_OpeningView2, 75);
                    rockinRaceway_CamEaseType = 0;
                    rockinRaceway_StateStep++;
                    break;
                case 4:
                    if (rockinRaceway_StateFrame >= 5) {
                        rockinRaceway_StateStep++;
                    }
                    break;
                case 6:
                    RR_CAM(rockinRaceway_OpeningView3, 75);
                    rockinRaceway_CamEaseType = 0;
                    rockinRaceway_StateFrame = 0;
                    rockinRaceway_StateStep++;
                    break;
                case 8:
                    RR_CAM(rockinRaceway_OpeningView4, 45);
                    rockinRaceway_CamEaseType = 2;
                    rockinRaceway_StateStep++;
                    break;
                case 10:
                    if (rockinRaceway_StateFrame != 3) {
                        if (rockinRaceway_StateFrame >= 4) {
                            rockinRaceway_State = 2;
                            rockinRaceway_StateStep = 0;
                        }
                    }
                    break;
                default:
                    if (rockinRaceway_StateStep == 9 && rockinRaceway_StateFrame == 20) {
                        GMesCreate(3);
                        HuAudSeqPlay(0x2E);
                    }
                    if (rockinRaceway_CamMoving == 0) {
                        if (rockinRaceway_StateStep == 3) {
                            HuAudSeqPlay(0x6D);
                        }
                        rockinRaceway_StateFrame = 0;
                        rockinRaceway_StateStep++;
                    }
                    break;
            }
            break;
        case 2:
            if (rockinRaceway_StateFrame == 8) {
                HuAudFXPlay(0x46C);
            }
            if (rockinRaceway_StateFrame == 30) {
                rockinRaceway_RaceOn = 1;
            }
            if (rockinRaceway_StateFrame == 20) {
                rockinRaceway_CameraMoveStop();
                rockinRaceway_CameraFollowCreate();
            }
            rockinRaceway_RanksUpdate(rockinRaceway_RaceOrder);
            if (rockinRaceway_RaceOn != 0) {
                rec[0] = ++rockinRaceway_RaceTime;
                rec[1] = rockinRaceway_RecordTime;
                rockinRaceway_TimeSplit(rec);
                rockinRaceway_OrderBoardSet((s32)rockinRaceway_RaceOrder);
                rockinRaceway_TimeBoardSet((s32)rec);
                rockinRaceway_HistoryRecord();
                rockinRaceway_TimeLeft--;
            }
            if (rockinRaceway_TimeLeft == 900) {
                mes = GMesCreate(0x1A, 0x1E, 0x9C, 0x38);
                D_800CD360_main[mes].x = 156.0f;
                D_800CD360_main[mes].y = 56.0f;
            } else if (rockinRaceway_TimeLeft < 900) {
                GMesTimerValueSet((rockinRaceway_TimeLeft + 29) / 30);
                if (rockinRaceway_TimeLeft == 0) {
                    GMesTimerEnd();
                }
            }
            rockinRaceway_Winner = rockinRaceway_WinnerGet();
            if (rockinRaceway_Winner != -1 || rockinRaceway_TimeLeft <= 0) {
                rockinRaceway_CameraFollowStop();
                rockinRaceway_CameraMoveStart();
                RR_CAM(rockinRaceway_FinishView, 10);
                rockinRaceway_CamEaseType = 2;
                if (rockinRaceway_Winner != -1) {
                    o1 = D_800EC598_minigame[rockinRaceway_RaceOrder[0]];
                    p1 = RR_PLAYER(o1);
                    for (i = 1; i < 4; i++) {
                        o2 = D_800EC598_minigame[rockinRaceway_RaceOrder[i]];
                        p2 = RR_PLAYER(o2);
                        if (p2->state == 1) {
                            continue;
                        }
                        if (fabs(p1->frontDist - p2->frontDist) < 30.0) {
                            rockinRaceway_CloseFinish = 3;
                            break;
                        }
                        if (p1->frontDist - p2->frontDist < 100.0) {
                            if (fabs(o1->trans.x - o2->trans.x) < 30.0) {
                                rockinRaceway_CloseFinish = 3;
                            } else {
                                rockinRaceway_CloseFinish = 1;
                            }
                            break;
                        }
                    }
                }
                for (i = 0; i < 4; i++) {
                    p1 = RR_PLAYER(D_800EC598_minigame[i]);
                    if (p1->sfxNoA != -1) {
                        HuAudFXStop(p1->sfxNoA);
                        p1->sfxNoA = -1;
                    }
                    if (p1->sfxNoB != -1) {
                        HuAudFXStop(p1->sfxNoB);
                        p1->sfxNoB = -1;
                    }
                }
                GMesCreate(14);
                HuAudSeqFadeOut(120);
                rockinRaceway_State = 3;
                rockinRaceway_StateStep = 0;
            }
            break;
        case 3:
            if (rockinRaceway_StateFrame == 3 && rockinRaceway_LoopSfxNo != -1) {
                HuAudFXVolSet(rockinRaceway_LoopSfxNo, 110);
                HuAudFXPitchSet(rockinRaceway_LoopSfxNo, 200);
            }
            if (GMesStatGet() == 0) {
                rockinRaceway_State = 4;
                rockinRaceway_StateStep = 0;
            }
            break;
        case 4:
            if (rockinRaceway_StateFrame >= 15) {
                if (rockinRaceway_Winner != -1) {
                    GwPlayer[RR_PLAYER(D_800EC598_minigame[rockinRaceway_Winner])->playerNo].bonusCoin += 10;
                    if (rockinRaceway_CloseFinish != 0) {
                        rockinRaceway_BoostFxPause();
                        rockinRaceway_SparksPause();
                        rockinRaceway_ReplayAdjust(rockinRaceway_Winner);
                        rockinRaceway_State = 5;
                        rockinRaceway_StateStep = 0;
                        break;
                    }
                }
                rockinRaceway_State = 6;
                rockinRaceway_StateStep = 0;
            }
            break;
        case 5:
            rockinRaceway_ReplayOn = 1;
            if (rockinRaceway_StateStep > 0 && rockinRaceway_StateStep < 29) {
                if (rockinRaceway_StateFrame >= 4.5f) {
                    if (rockinRaceway_StateStep == 10) {
                        rockinRaceway_AfterImageSave(0, 9);
                    }
                    rockinRaceway_StateStep++;
                    rockinRaceway_StateFrame = 0;
                }
            } else if (rockinRaceway_StateStep < 33) {
                if (rockinRaceway_StateFrame >= 7.5f) {
                    rockinRaceway_StateStep++;
                    rockinRaceway_StateFrame = 0;
                }
            } else if (rockinRaceway_StateFrame >= 30.0f) {
                rockinRaceway_StateStep++;
                rockinRaceway_StateFrame = 0;
            }
            if (rockinRaceway_StateStep < 30) {
                rockinRaceway_ReplayShow(rockinRaceway_StateStep);
                if (rockinRaceway_LoopSfxNo != -1) {
                    t = rockinRaceway_StateStep / 30.0f;
                    HuAudFXVolSet(rockinRaceway_LoopSfxNo, rockinRaceway_Lerp(t, 64.0f, 110.0f));
                    HuAudFXPitchSet(rockinRaceway_LoopSfxNo, (s16)rockinRaceway_Lerp(t, 0.0f, 200.0f));
                }
                RR_CAM(rockinRaceway_ReplayView, 1);
            } else if (rockinRaceway_StateStep < 34) {
                if (rockinRaceway_LoopSfxNo != -1) {
                    HuAudFXVolSet(rockinRaceway_LoopSfxNo, 110);
                    HuAudFXPitchSet(rockinRaceway_LoopSfxNo, 200);
                }
                rockinRaceway_ReplayShow(29);
                rockinRaceway_CameraMoveTo(65535.0f, 65535.0f, 65535.0f, 65535.0f, 65535.0f, 65535.0f,
                                             rockinRaceway_ReplayEndZoom - (rockinRaceway_StateStep - 29) * 100, 1);
            } else {
                RR_CAM(rockinRaceway_FinishView, 1);
                rockinRaceway_BoostFxResume();
                rockinRaceway_SparksResume();
                rockinRaceway_ReplayOn = 0;
                rockinRaceway_State = 6;
                rockinRaceway_StateStep = 0;
            }
            break;
        case 6:
            switch (rockinRaceway_StateStep) {
                case 0:
                    if (rockinRaceway_StateFrame >= 15.0f || rockinRaceway_CloseFinish == 0) {
                        if (rockinRaceway_Winner != -1 && rockinRaceway_RaceTime < rockinRaceway_RecordTime) {
                            rockinRaceway_RecordTime = rockinRaceway_RaceTime;
                            ((void (*)(s16, u16))GWMgRecordSet)(3, rockinRaceway_RecordTimeLow);
                            GMesCreate(0x1B);
                            rockinRaceway_RecordPopTimer = 15;
                            D_80111AD4_rockin_raceway = 99;
                            rockinRaceway_NewRecord = 1;
                            rockinRaceway_StateStep++;
                        } else {
                            rockinRaceway_StateStep = 2;
                        }
                        rec[0] = rockinRaceway_RaceTime;
                        rec[1] = rockinRaceway_RecordTime;
                        rockinRaceway_TimeSplit(rec);
                        rockinRaceway_StateFrame = 0;
                    }
                    break;
                case 1:
                    if (rockinRaceway_StateFrame >= 75.0f) {
                        rockinRaceway_StateStep++;
                        rockinRaceway_StateFrame = 0;
                    }
                    break;
                case 2:
                    if (rockinRaceway_Winner != -1) {
                        p1 = RR_PLAYER(D_800EC598_minigame[rockinRaceway_Winner]);
                        GMesCreate(0x16, p1->chr);
                        if (rockinRaceway_NewRecord == 0) {
                            HuAudSeqPlay(0x65);
                            D_80111AD4_rockin_raceway = 0x8A;
                        } else {
                            HuAudSeqPlay(0x6A);
                        }
                        CharFXPlayPlayer(0x28F, p1->playerNo);
                        rockinRaceway_CameraMoveStop();
                        rockinRaceway_CameraFollowStart();
                    } else {
                        if (rockinRaceway_NewRecord == 0) {
                            HuAudSeqPlay(0x6C);
                            D_80111AD4_rockin_raceway = 0x90;
                        }
                        GMesCreate(0x20);
                    }
                    rockinRaceway_StateStep++;
                    rockinRaceway_StateFrame = 0;
                    break;
                case 3:
                    if (GMesStatGet() == 0) {
                        rockinRaceway_StateStep++;
                        rockinRaceway_StateFrame = 0;
                    }
                    break;
                case 4:
                    if (rockinRaceway_StateFrame >= 15) {
                        WipeCreateOut(0, 16);
                        HuAudSeqFadeOut(16);
                        HuAudFXFadeOutAll(16);
                        rockinRaceway_StateFrame = 0;
                        rockinRaceway_StateStep++;
                    }
                    break;
                default:
                    if (WipeStatGet() == 0) {
                        obj->func = (omObjFunc)rockinRaceway_ExitOverlay;
                    }
                    break;
            }
            break;
    }
    rockinRaceway_TimerSpritesUpdate();
    rockinRaceway_FrameCount++;
    if (rockinRaceway_PrevState == rockinRaceway_State) {
        rockinRaceway_StateFrame++;
    } else {
        rockinRaceway_StateFrame = 0;
        rockinRaceway_PrevState = rockinRaceway_State;
    }
}

// Stop sounds and leave the overlay.
void rockinRaceway_ExitOverlay(void) {
    HuAudSeqStop();
    omOvlReturnEx(1);
}

extern s32 rockinRaceway_ExitTimer;

// Fade out and leave when D_800D530C_main is 1.
void rockinRaceway_ExitCheck(omObjData *obj) {
    if (rockinRaceway_ExitTimer != 0) {
        if (rockinRaceway_ExitTimer == 1) {
            obj->func = (omObjFunc)rockinRaceway_ExitOverlay;
        }
        rockinRaceway_ExitTimer--;
    } else if (D_800D530C_main == 1 && WipeStatGet() == 0) {
        rockinRaceway_ExitTimer = 16;
        WipeCreateOut(0, rockinRaceway_ExitTimer);
        HuAudSeqFadeOut(rockinRaceway_ExitTimer);
        HuAudFXFadeOutAll(rockinRaceway_ExitTimer);
    }
}

// Allocate the racers, pick their lanes and add their objects.
void rockinRaceway_RacersInit(void) {
    RacewayRacer *racer;
    s32 j;
    s32 i;
    RacewayTrack *entry;

    rockinRaceway_Racers = HuMemAllocTag(4 * sizeof(RacewayRacer), 31000);
    rockinRaceway_Winner = -1;
    rockinRaceway_ReplayOn = 0;
    rockinRaceway_AfterImages = HuMemAllocTag(2 * sizeof(RacewayAfterImages), 31000);
    memset(rockinRaceway_AfterImages, 0, 2 * sizeof(RacewayAfterImages));
    for (i = 0, racer = rockinRaceway_Racers; i < 4; i++, racer++) {
        memset(racer, 0, sizeof(RacewayRacer));
        racer->no = i;
        racer->playerNo = rockinRaceway_LanePlayerTbl[i][0];
        racer->pad = GwPlayer[racer->playerNo].pad;
        racer->chr = GwPlayer[racer->playerNo].chr;
        if (GwPlayer[racer->playerNo].stat & 1) {
            racer->isCpu = 1;
        } else {
            racer->isCpu = 0;
        }
        racer->difficulty = GwPlayer[racer->playerNo].cpu_difficulty;
        racer->lane = GwPlayer[racer->playerNo].group;
        for (j = 0; j < 4; j++) {
            if (rockinRaceway_LaneTakenTbl[racer->lane] == -1) {
                rockinRaceway_LaneTakenTbl[racer->lane] = racer->lane;
                break;
            }
            racer->lane++;
            if (racer->lane >= 4) {
                racer->lane -= 4;
            }
        }
        entry = &rockinRaceway_Tracks[racer->lane];
        racer->laneStart = entry->length - rockinRaceway_ShortestTrack;
        if (racer->laneStart < 0.0f) {
            racer->laneStart = 0.0f;
        }
        rockinRaceway_GaugeCreate(racer->lane, racer->chr);
        D_800EC598_minigame[(u16)D_800EC280_minigame] = omAddObj(i + 0x10, 10, 60, -1, rockinRaceway_RacerCreate);
        rockinRaceway_ObjSetData(D_800EC598_minigame[(u16)D_800EC280_minigame], (u32)&rockinRaceway_Racers[i]);
        D_800EC280_minigame++;
    }
}

void rockinRaceway_RacerUpdate(omObjData *);
extern u16 rockinRaceway_ChrModelTbl[];
extern u32 rockinRaceway_AfterImageAttrTbl[];

// Load a racer's models and set their starting values.
void rockinRaceway_RacerCreate(omObjData *obj) {
    RacewayRacer *racer = (RacewayRacer *)rockinRaceway_ObjGetData(obj);
    u16 no;
    u32 model;
    s32 level;
    s32 i;

    obj->func = rockinRaceway_RacerUpdate;
    no = racer->chr;
    obj->model[0] = ModelRead3(rockinRaceway_ChrModelTbl[no] | 0x4D0000, 0x299);
    obj->model[1] = ModelRead3(9, 0x299);
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            obj->model[3] = ModelRead3(rockinRaceway_ChrModelTbl[no] | 0x4D0000, 0x28D);
            Hu3DModelColorChangeInit(obj->model[3]);
            Hu3DModelTPLvlSet(obj->model[3], 0x40);
            Hu3DModelDynamicFree(obj->model[3]);
        } else {
            obj->model[i + 3] = Hu3DModelLink(obj->model[3]);
        }
        Hu3DModelTaskModeSet(obj->model[i + 3], rockinRaceway_AfterImageAttrTbl[i % 3]);
    }
    switch (racer->difficulty) {
        case 0:
            level = 0;
            break;
        case 1:
            level = 1;
            break;
        case 2:
            level = 2;
            break;
        default:
            level = 3;
            break;
    }
    racer->state = 0;
    racer->sfxNoA = -1;
    racer->sfxNoB = -1;
    racer->stepCount = 0;
    racer->frame = 0;
    racer->speed = 0.0f;
    racer->bobAngle = 0.0f;
    racer->stamina = 1.0f;
    racer->rank = 0;
    racer->button = 0;
    racer->boostTimer = 0;
    racer->cpuRestAt = level * 200 + ((rand8() << 8) | rand8()) % 300 + 300;
    racer->cpuRest = ((rand8() << 8) | rand8()) % 1000;
    if (racer->cpuRestAt != 0) {
        racer->cpuRest %= racer->cpuRestAt;
    }
    racer->cpuHold = 0;
    racer->cpuPress = 0;
    racer->tilt = racer->spinAngle = racer->dist = racer->frontDist = racer->noseLength = 0.0f;
    racer->pos.x = racer->pos.y = racer->pos.z = 0.0f;
    racer->rot.x = racer->rot.y = racer->rot.z = 0.0f;
    racer->dist = rockinRaceway_TrackPosGet(racer->lane, racer->laneStart, racer->dist, 0.0f, (s16 *)&racer->segment, &racer->ratio, &racer->pos, &racer->rot.x);
    obj->model[2] = model = ModelRead3(0x4D0009, 0x99);
    Hu3DModelPosSet(model, racer->pos.x - 100.0 * 0.7f, racer->pos.y, racer->pos.z);
    Hu3DMotionSpeedSet(model, 0.0f);
    obj->trans.x = racer->pos.x;
    obj->trans.y = racer->pos.y;
    obj->trans.z = racer->pos.z;
    obj->rot.x = racer->rot.x;
    obj->rot.y = racer->rot.y;
    obj->rot.z = racer->rot.z;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
}

void rockinRaceway_RacerMove(omObjData *);
void rockinRaceway_CameraRacerAdd(RacewayPosView *, f32);

// Run one racer according to the game's state.
void rockinRaceway_RacerUpdate(omObjData *obj) {
    RacewayRacer *racer = (RacewayRacer *)rockinRaceway_ObjGetData(obj);
    HmfModel *src;
    HmfModel *dst;
    s32 i;

    if (rockinRaceway_ReplayOn != 0) {
        for (i = 0; i < 2; i++) {
            if (rockinRaceway_AfterImages[i].entry[racer->playerNo].saved != 0) {
                Hu3DModelAttrChange(obj->model[i + 3], 4, 0);
            } else {
                Hu3DModelAttrChange(obj->model[i + 3], 4, 4);
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            Hu3DModelAttrChange(obj->model[i + 3], 4, 4);
        }
    }
    for (i = 1; i >= 0; i--) {
        if (i != 0) {
            src = &HmfModelData[obj->model[i + 2]];
        } else {
            src = &HmfModelData[obj->model[0]];
        }
        dst = &HmfModelData[obj->model[i + 3]];
        dst->pos.x = src->pos.x;
        dst->pos.y = src->pos.y;
        dst->pos.z = src->pos.z;
        dst->rot.x = src->rot.x;
        dst->rot.y = src->rot.y;
        dst->rot.z = src->rot.z;
        dst->scale.x = src->scale.x;
        dst->scale.y = src->scale.y;
        dst->scale.z = src->scale.z;
    }
    switch (rockinRaceway_State) {
        case 2:
            Hu3DMotionSpeedSet(obj->model[2], 1.0f);
            if (racer->isCpu != 0) {
                rockinRaceway_CpuInput(obj);
            }
            if (rockinRaceway_RaceOn == 0) {
                racer->speed = 0.0f;
                racer->bobAngle = 0.0f;
                racer->stamina = 1.0f;
            }
            racer->speed -= 0.009f;
            if (racer->speed < 0.01f) {
                racer->speed = 0.0f;
            }
            if (racer->speed == 0.0f) {
                racer->button = 0xE000;
            } else {
                racer->bobAngle += 20.0f;
                if (racer->bobAngle >= 360.0f) {
                    racer->bobAngle -= 360.0f;
                    CharFXPlayPlayer((racer->stepCount & 1) == 0 ? 0x45A : 0x463, racer->playerNo);
                    racer->stepCount++;
                }
            }
            switch (racer->state) {
                case 0:
                case 2:
                    rockinRaceway_RacerPaddle((RacewayPlayerView *)racer);
                    if (rockinRaceway_RaceOn == 0) {
                        racer->speed = 0.0f;
                        racer->bobAngle = 0.0f;
                        racer->stamina = 1.0f;
                    }
                    rockinRaceway_RacerStamina(racer);
                    break;
                case 1:
                    rockinRaceway_RacerSpinOut((RacewaySpinState *)racer);
                    break;
            }
            rockinRaceway_CameraRacerAdd((RacewayPosView *)racer, 0.03f);
            rockinRaceway_RacerMove(obj);
            break;
        case 5:
            break;
        case 3:
        case 4:
        case 6:
            switch (racer->state) {
                case 0:
                case 2:
                    racer->speed = rockinRaceway_Lerp(0.1f, racer->speed, 0.65f);
                    rockinRaceway_RacerStamina(racer);
                    racer->bobAngle += 20.0f;
                    if (racer->bobAngle >= 360.0f) {
                        racer->bobAngle -= 360.0f;
                    }
                    break;
                case 1:
                    if (racer->no == rockinRaceway_Winner) {
                        racer->state = 0;
                        racer->stamina = 1.0f;
                        racer->bobAngle = 0.0f;
                        racer->spinAngle = 0.0f;
                    } else {
                        rockinRaceway_RacerSpinOut((RacewaySpinState *)racer);
                    }
                    break;
            }
            if (rockinRaceway_State == 6 && racer->no == rockinRaceway_Winner) {
                rockinRaceway_CameraRacerAdd((RacewayPosView *)racer, 0.1f);
            }
            rockinRaceway_RacerMove(obj);
            break;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 0.6f, 0.6f, 0.6f);
    racer->frame++;
}

// Computer racer: decide when to press the button.
void rockinRaceway_CpuInput(omObjData *obj) {
    s32 jump = 0;
    RacewayRacer *racer = (RacewayRacer *)rockinRaceway_ObjGetData(obj);
    s32 level;

    switch (racer->difficulty) {
        case 0:
            level = 0;
            break;
        case 1:
            level = 1;
            break;
        case 2:
            level = 2;
            break;
        default:
            level = 3;
            break;
    }
    switch (rockinRaceway_TrackCpuHintGet(racer->lane, racer->segment)) {
        case 1:
            if (racer->stamina >= 0.5f) {
                racer->cpuPress = 1;
            }
            break;
        case 2:
            racer->cpuPress = 1;
            break;
    }
    if (racer->cpuPress == 0) {
        if (racer->cpuRest < 0 && racer->state != 2) {
            racer->cpuRest++;
            if (racer->cpuRest == 0) {
                racer->cpuRest = 0;
            } else {
                D_800D5558_main[racer->pad] = 0;
                return;
            }
        } else {
            if (rockinRaceway_StateFrame > 60) {
                racer->cpuRest += (rand8() & 3) + 2;
            }
            if (racer->cpuRest >= racer->cpuRestAt) {
                racer->cpuRest = -(rand16() % 30 + 30);
            }
        }
        if (racer->speed < rockinRaceway_CpuSpeedTbl[level][0]) {
            racer->cpuPress = 1;
        } else if (racer->state == 2) {
            racer->cpuPress = 1;
        } else if (racer->speed < rockinRaceway_CpuSpeedTbl[level][1] && (rand8() & 0x3F) == 0) {
            racer->cpuPress = 1;
        }
    }
    if (racer->cpuPress != 0) {
        racer->cpuHold++;
        if (racer->cpuHold > rockinRaceway_CpuPressFramesTbl[level]) {
            racer->cpuHold = 0;
            racer->cpuPress = 0;
            jump = 1;
        }
    }
    if (jump) {
        if (racer->button == 0x8000) {
            D_800D5558_main[racer->pad] = 0x8000;
        } else {
            D_800D5558_main[racer->pad] = 0x6000;
        }
    }
}

extern f32 rockinRaceway_AccelTbl[];

// Speed up and use stamina on a correct press, which alternates A with B or Z.
void rockinRaceway_RacerPaddle(RacewayPlayerView *player) {
    if (D_800D5558_main[player->pad] & player->button) {
        player->speed += rockinRaceway_AccelTbl[player->rank] * 0.1f;
        if (player->speed >= 1.0f) {
            player->speed = 1.0f;
        }
        if (D_800D5558_main[player->pad] == 0x8000) {
            player->button = 0x6000;
        } else {
            player->button = 0x8000;
        }
        player->stamina -= 0.05f;
        if (player->stamina < 0.0f) {
            player->stamina = 0.0f;
        }
    }
}

// Spin out a racer whose stamina is gone, otherwise recover it, and count down a boost.
void rockinRaceway_RacerStamina(RacewayRacer *racer) {
    if (racer->stamina <= 0.0f && rockinRaceway_State == 2) {
        racer->state = 1;
        HuAudFXPlayPlayerChecked(0x458, racer->playerNo);
        HuAudFXPlayPlayerChecked(0x459, racer->playerNo);
        rockinRaceway_SfxQueueAdd(0x286, 3, 3, (s16)racer->playerNo);
        if (rockinRaceway_State == 2) {
            omVibrate(racer->playerNo, 2, 2, 20);
        }
    } else {
        racer->stamina += 0.008f;
        if (racer->stamina > 1.0f) {
            racer->stamina = 1.0f;
        }
    }
    if (racer->state == 2) {
        if (!(racer->frame & 0x1F)) {
            rockinRaceway_BoostFxStart(racer->pos.x + 200.0 * 0.1f, racer->pos.y + 200.0 * 0.7f, racer->pos.z);
        }
        racer->stamina = 1.0f;
        if (--racer->boostTimer == 0) {
            if (rockinRaceway_State == 2) {
                if (racer->sfxNoA != -1) {
                    HuAudFXStop(racer->sfxNoA);
                    racer->sfxNoA = -1;
                }
                if (racer->sfxNoB != -1) {
                    HuAudFXStop(racer->sfxNoB);
                    racer->sfxNoB = -1;
                }
            }
            racer->boostTimer = 0;
            racer->state = 0;
        }
    }
}

// Spin the racer until the stamina is back.
void rockinRaceway_RacerSpinOut(RacewaySpinState *state) {
    state->speed = 0.0f;
    if (state->stamina >= 0.975f) {
        state->spinAngle = rockinRaceway_AngleStep(state->speed, state->spinAngle, 30.0f);
        if (rockinRaceway_AngleDiff(0.0f, state->spinAngle) < 0.5f) {
            state->bobAngle = 0;
            state->spinAngle = 0.0f;
            state->state = 0;
        }
    } else {
        state->spinAngle += 30.0f;
        if (state->spinAngle >= 360.0f) {
            state->spinAngle -= 360.0f;
        }
        if (state->frame & 3) {
            rockinRaceway_RacerSpark(state);
        }
        state->stamina += 0.025f;
    }
}

void Hu3DMtxRotApply(f32 (*)[4], f32, f32, f32);
extern f32 rockinRaceway_RankSpeedTbl[];

// Move the racer along their lane.
void rockinRaceway_RacerMove(omObjData *obj) {
    f32 mtx[4][4];
    RacewayRacer *racer = (RacewayRacer *)rockinRaceway_ObjGetData(obj);
    f32 speed;

    speed = racer->speed * rockinRaceway_RankSpeedTbl[racer->rank] * 3.0f;
    racer->tilt = sindf(racer->bobAngle) * racer->speed * 30.0f;
    racer->dist = rockinRaceway_TrackPosGet(racer->lane, racer->laneStart, racer->dist, speed, (s16 *)&racer->segment, &racer->ratio, &racer->pos, &racer->rot.x);
    if (racer->tilt > 0.0f) {
        HuMtxIdentF(mtx);
        Hu3DMtxRotApply(mtx, racer->tilt, 0.0f, 0.0f);
        Hu3DMtxTransApply(mtx, 0.0f, 0.0f, 47.0f);
        racer->noseLength = mtx[3][2];
    } else {
        racer->noseLength = 47.0f;
    }
    racer->frontDist = racer->dist + racer->noseLength;
    obj->trans.x = racer->pos.x;
    obj->trans.y = racer->pos.y;
    obj->trans.z = racer->pos.z;
    obj->rot.x = racer->rot.x + racer->tilt;
    obj->rot.y = racer->rot.y + racer->spinAngle;
}

// Note where each racer is for one of the replay's afterimages.
void rockinRaceway_AfterImageSave(s32 slot, s32 holdTime) {
    omObjData *obj;
    RacewayRacer *racer;
    RacewayAfterImages *results;
    s32 i;

    for (i = 0; i < 4; i++) {
        obj = D_800EC598_minigame[i];
        racer = (RacewayRacer *)rockinRaceway_ObjGetData(obj);
        results = &rockinRaceway_AfterImages[slot];
        if (results->entry[racer->playerNo].saved == 0) {
            results->entry[racer->playerNo].saved = 1;
            results->entry[racer->playerNo].holdTime = holdTime;
            results->entry[racer->playerNo].trans.x = obj->trans.x;
            results->entry[racer->playerNo].trans.y = obj->trans.y;
            results->entry[racer->playerNo].trans.z = obj->trans.z;
            results->entry[racer->playerNo].rot.x = obj->rot.x;
            results->entry[racer->playerNo].rot.y = obj->rot.y;
            results->entry[racer->playerNo].rot.z = obj->rot.z;
            results->entry[racer->playerNo].scale.x = obj->scale.x;
            results->entry[racer->playerNo].scale.y = obj->scale.y;
            results->entry[racer->playerNo].scale.z = obj->scale.z;
        }
    }
}

typedef struct RacewayRank {
    /* 0x00 */ s32 no;
    /* 0x04 */ s32 segment;
    /* 0x08 */ s32 lane;
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 ratio;
    /* 0x14 */ f32 frontDist;
} RacewayRank;

// Sort the racers into race order.
void rockinRaceway_RanksUpdate(s32 *order) {
    RacewayRank rank[4];
    RacewayRank temp;
    RacewayRacer *racer;
    s32 i;
    s32 j;
    s32 k;
    s32 swap;

    for (i = 0; i < 4; i++) {
        racer = (RacewayRacer *)rockinRaceway_ObjGetData(D_800EC598_minigame[i]);
        rank[i].no = i;
        rank[i].segment = racer->segment;
        rank[i].lane = racer->lane;
        rank[i].x = D_800EC598_minigame[i]->trans.x + racer->noseLength;
        rank[i].ratio = racer->ratio;
        rank[i].frontDist = racer->frontDist;
    }
    for (i = 0; i < 64; i++) {
        j = rand8() & 3;
        k = rand8() & 3;
        temp = rank[j];
        rank[j] = rank[k];
        rank[k] = temp;
    }
    for (i = 0; i < 3; i++) {
        for (j = i + 1; j < 4; j++) {
            swap = 0;
            if (rank[i].segment >= rockinRaceway_FinishSegTbl[rank[i].lane] - 1 && rank[j].segment >= rockinRaceway_FinishSegTbl[rank[j].lane] - 1 && rank[i].x < rank[j].x) {
                swap = 1;
            } else if (rank[i].segment < rank[j].segment) {
                swap = 1;
            } else if (rank[i].segment == rank[j].segment && rank[i].ratio < rank[j].ratio) {
                swap = 1;
            }
            if (swap) {
                temp = rank[i];
                rank[i] = rank[j];
                rank[j] = temp;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        racer = (RacewayRacer *)rockinRaceway_ObjGetData(D_800EC598_minigame[i]);
        for (j = 0; j < 4; j++) {
            if (rank[j].no == i) {
                break;
            }
        }
        if (j >= 4) {
            j = 3;
        }
        racer->rank = j;
    }
    for (i = 0; i < 4; i++) {
        order[i] = ((RacewayRacer *)rockinRaceway_ObjGetData(D_800EC598_minigame[rank[i].no]))->playerNo;
    }
}

// The first-ranked racer past the finish line, or -1.
s32 rockinRaceway_WinnerGet(void) {
    RacewayRankView *racer;
    s32 i;

    for (i = 0; i < 4; i++) {
        racer = (RacewayRankView *)rockinRaceway_ObjGetData(D_800EC598_minigame[i]);
        if (racer->segment < rockinRaceway_FinishSegTbl[racer->lane] - 1) {
            continue;
        }
        if (D_800EC598_minigame[i]->trans.x + racer->noseLength >= 340.000009536743164) {
            break;
        }
    }
    if (i < 4) {
        for (i = 0; i < 4; i++) {
            if (((RacewayRankView *)rockinRaceway_ObjGetData(D_800EC598_minigame[i]))->rank == 0) {
                return i;
            }
        }
    }
    return -1;
}

// Load the eight panels and put them on the lanes.
void rockinRaceway_PanelsCreate(void) {
    f32 rot[3];
    Vec pos;
    RacewayPanel *pickup;
    RacewayRacer *racer;
    s32 i;

    rockinRaceway_Panels = pickup = HuMemAllocTag(8 * sizeof(RacewayPanel), 31000);
    for (i = 0; i < 8; i++, pickup++) {
        memset(pickup, 0, sizeof(RacewayPanel));
        if (i == 0) {
            pickup->model0 = ModelRead3(0x4D0007, 0x99);
            pickup->model1 = ModelRead3(0x4D0008, 0x99);
        } else {
            pickup->model0 = Hu3DModelLink(rockinRaceway_Panels->model0);
            pickup->model1 = Hu3DModelLink(rockinRaceway_Panels->model1);
        }
        Hu3DModelAttrChange(pickup->model0, 4, 4);
        Hu3DModelAttrChange(pickup->model1, 4, 4);
        pickup->kind = 0;
        pickup->toggleTimer = 0;
        pickup->active = 0;
        pickup->pos.x = pickup->pos.y = pickup->pos.z = 0.0f;
        pickup->vel.x = pickup->vel.y = pickup->vel.z = 0.0f;
    }
    for (i = 0, racer = rockinRaceway_Racers; i < 4; i++, racer++) {
        rockinRaceway_TrackPosGet(racer->lane, racer->laneStart, 1500.0f, 0.0f, NULL, NULL, &pos, rot);
        rockinRaceway_PanelAdd(&pos, 0, 90);
        rockinRaceway_PanelAdd((Vec *)&rockinRaceway_Tracks[i].points[rockinRaceway_TrackPanelPointTbl[i][0] * 3], 0, 30);
    }
    omSetStatBit(omAddObj(30, 0, 0, -1, rockinRaceway_PanelsUpdate), 0xA0);
}

// Use a free panel at a position.
s32 rockinRaceway_PanelAdd(Vec *pos, s32 hasVel, u16 togglePeriod) {
    s32 i;
    RacewayPanel *p;

    i = 0;
    p = rockinRaceway_Panels;
    for (; i < 8; i++, p++) {
        if (p->active == 0) {
            break;
        }
    }
    if (i >= 8) {
        return -1;
    }
    p->active = 1;
    p->togglePeriod = togglePeriod;
    p->kind = 0;
    if (pos != NULL) {
        p->pos.x = pos->x;
        p->pos.y = pos->y;
        p->pos.z = pos->z;
    } else {
        p->pos.x = p->pos.y = p->pos.z = 0.0f;
    }
    if (hasVel) {
        p->vel.x = pos->x;
        p->vel.y = pos->y;
        p->vel.z = pos->z;
    } else {
        p->vel.x = p->vel.y = p->vel.z = 0.0f;
    }
    Hu3DModelPosSet(p->model0, p->pos.x, p->pos.y, p->pos.z);
    Hu3DModelPosSet(p->model1, p->pos.x, p->pos.y, p->pos.z);
    return i;
}

// Alternate each panel between its two looks and move it.
void rockinRaceway_PanelsUpdate(omObjData *obj) {
    RacewayPanel *pickup;
    s16 show;
    s16 hide;
    s32 i;

    if (omPauseChk() + D_800D6A90_main == 0 && rockinRaceway_State == 2) {
        rockinRaceway_PanelsCheck();
    }
    for (i = 0, pickup = rockinRaceway_Panels; i < 8; i++, pickup++) {
        if (pickup->active != 0) {
            if (omPauseChk() + D_800D6A90_main == 0 && rockinRaceway_State == 2) {
                if (++pickup->toggleTimer >= pickup->togglePeriod) {
                    pickup->toggleTimer = 0;
                    pickup->kind ^= 1;
                }
            }
            if (pickup->kind & 1) {
                show = pickup->model1;
                hide = pickup->model0;
            } else {
                show = pickup->model0;
                hide = pickup->model1;
            }
            Hu3DModelAttrChange(show, 4, 0);
            Hu3DModelAttrChange(hide, 4, 4);
            pickup->pos.x += pickup->vel.x;
            pickup->pos.y += pickup->vel.y;
            pickup->pos.z += pickup->vel.z;
            Hu3DModelPosSet(show, pickup->pos.x, pickup->pos.y, pickup->pos.z);
            Hu3DModelPosSet(hide, pickup->pos.x, pickup->pos.y, pickup->pos.z);
            Hu3DModelScaleSet(show, 1.0f, 1.0f, 1.0f);
            Hu3DModelScaleSet(hide, 1.0f, 1.0f, 1.0f);
            if (rockinRaceway_State >= 3) {
                pickup->active = 0;
                Hu3DModelAttrChange(show, 4, 4);
                Hu3DModelAttrChange(hide, 4, 4);
            }
        }
    }
}

// Take the panel at a position and return its kind, or -1.
s32 rockinRaceway_PanelTake(Vec *pos) {
    s32 i;
    RacewayPanel *p;
    f32 dx;
    f32 dy;
    f32 dz;

    i = 0;
    p = rockinRaceway_Panels;
    for (; i < 8; i++, p++) {
        if (p->active != 0) {
            dx = p->pos.x - pos->x;
            dy = p->pos.y - pos->y;
            dz = p->pos.z - pos->z;
            if (dx * dx + dy * dy + dz * dz < 3600.0002861023004) {
                Hu3DModelAttrChange(p->model0, 4, 4);
                Hu3DModelAttrChange(p->model1, 4, 4);
                p->active = 0;
                if (rockinRaceway_LoopSfxNo == -1 && rockinRaceway_LoopSfxDelay == rockinRaceway_LoopSfxNo && p->togglePeriod == 30) {
                    rockinRaceway_LoopSfxDelay = 4;
                }
                break;
            }
        }
    }
    if (i < 8) {
        return p->kind;
    }
    return -1;
}

// Boost or spin out racers who reach a panel.
void rockinRaceway_PanelsCheck(void) {
    RacewayRacer *racer;
    s32 i;

    for (i = 0; i < 4; i++) {
        racer = (RacewayRacer *)rockinRaceway_ObjGetData(D_800EC598_minigame[i]);
        switch (rockinRaceway_PanelTake(&racer->pos)) {
            case 0:
                racer->state = 2;
                racer->stamina = 1.0f;
                racer->boostTimer = 300;
                racer->frame |= 0xE;
                if (rockinRaceway_State == 2) {
                    omVibrate(racer->playerNo, 10, 0, 10);
                    if (rockinRaceway_State == 2) {
                        if (racer->sfxNoA != -1) {
                            HuAudFXStop(racer->sfxNoA);
                            racer->sfxNoA = -1;
                        }
                        if (racer->sfxNoB != -1) {
                            HuAudFXStop(racer->sfxNoB);
                            racer->sfxNoB = -1;
                        }
                    }
                }
                racer->sfxNoA = HuAudFXPlayPlayerChecked(0x46D, racer->playerNo);
                racer->sfxNoB = HuAudFXPlayPlayerChecked(0x46E, racer->playerNo);
                break;
            case 1:
                racer->state = 1;
                racer->stamina = 0.0f;
                if (rockinRaceway_State == 2) {
                    if (racer->sfxNoA != -1) {
                        HuAudFXStop(racer->sfxNoA);
                        racer->sfxNoA = -1;
                    }
                    if (racer->sfxNoB != -1) {
                        HuAudFXStop(racer->sfxNoB);
                        racer->sfxNoB = -1;
                    }
                }
                HuAudFXPlayPlayerChecked(0x458, racer->playerNo);
                HuAudFXPlayPlayerChecked(0x459, racer->playerNo);
                rockinRaceway_SfxQueueAdd(0x286, 3, 3, (s16)racer->playerNo);
                if (rockinRaceway_State == 2) {
                    omVibrate(racer->playerNo, 2, 2, 20);
                }
                break;
        }
    }
}

// Load the effects shown over a boosted racer.
void rockinRaceway_BoostFxCreate(void) {
    omObjData *obj;
    HmfModel *hmf;
    s32 i;

    rockinRaceway_BoostFxObj = obj = omAddObj(29, 13, 0, -1, rockinRaceway_BoostFxUpdate);
    obj->model[0] = -1;
    for (i = 1; i < 13; i++) {
        obj->model[i] = ModelRead3(0x1001F, 0x899);
        Hu3DModelObjAllAttrChange(obj->model[i], 0x600, 0x400);
        Hu3DModelScaleSet(obj->model[i], 1.0f, 1.0f, 1.0f);
        hmf = &HmfModelData[obj->model[i]];
        hmf->unk40 = 0.0f;
        hmf->unk44 = 1.0f;
        Hu3DModelAttrChange(obj->model[i], 4, 4);
    }
    rockinRaceway_BoostFxSaves = HuMemAllocTag(0x240, 31000);
    memset(rockinRaceway_BoostFxSaves, 0, 0x240);
    rockinRaceway_BoostFxPaused = 0;
}

// Hide effects that have finished.
void rockinRaceway_BoostFxUpdate(omObjData *obj) {
    HmfModel *m;
    s16 model;
    s32 i;

    if (rockinRaceway_BoostFxPaused == 0) {
        for (i = 1; i < 13; i++) {
            model = obj->model[i];
            if (model != -1) {
                m = &HmfModelData[model];
                if (!(m->unk18 & 4) && D_800CCF58_main[m->unk02].unk02 <= m->unk40) {
                    m->unk18 |= 4;
                    m->unk40 = 0.0f;
                }
            }
        }
    }
}

// Show a free effect at a position.
void rockinRaceway_BoostFxStart(f32 x, f32 y, f32 z) {
    HmfModel *m;
    omObjData *fxObj2;
    omObjData *fxObj;
    s16 model;
    s32 i;
    HmfModel *fx;
    fxObj = (fxObj2 = rockinRaceway_BoostFxObj);
    i = 1;
    do {
        model = fxObj->model[i];
        if (model != (-1)) {
            m = &HmfModelData[model];
            if (m->unk18 & 4) {
                m->pos.x = x;
                m->pos.y = y;
                m->pos.z = z;
                m->rot.x = CRot.x;
                m->rot.y = CRot.y;
                fx = m;
                m->rot.z = CRot.z;
                m->unk18 &= ~4;
                m->unk40 = 0.0f;
                fx->unk44 = 1.5f;
                return;
            }
        }
        i++;
    } while (i < 13);
}

// Save and hide the effects.
void rockinRaceway_BoostFxPause(void) {
    omObjData *obj = rockinRaceway_BoostFxObj;
    RacewayFxSave *save = rockinRaceway_BoostFxSaves;
    HmfModel *model;
    s16 id;
    s32 i;

    if (rockinRaceway_BoostFxPaused == 0) {
        for (i = 1; i < 13; i++, save++) {
            id = obj->model[i];
            if (id != -1) {
                model = &HmfModelData[id];
                save->attr = model->unk18;
                save->motionTime = model->unk40;
                save->motionSpeed = model->unk44;
                save->pos.x = model->pos.x;
                save->pos.y = model->pos.y;
                save->pos.z = model->pos.z;
                save->rot.x = model->rot.x;
                save->rot.y = model->rot.y;
                save->rot.z = model->rot.z;
                save->scale.x = model->scale.x;
                save->scale.y = model->scale.y;
                save->scale.z = model->scale.z;
                model->unk18 |= 4;
                model->unk40 = model->unk44 = 0.0f;
            }
        }
        rockinRaceway_BoostFxPaused = 1;
    }
}

// Bring back the saved effects.
void rockinRaceway_BoostFxResume(void) {
    omObjData *obj = rockinRaceway_BoostFxObj;
    RacewayFxSave *save = rockinRaceway_BoostFxSaves;
    HmfModel *model;
    s16 id;
    s32 i;

    if (rockinRaceway_BoostFxPaused != 0) {
        for (i = 1; i < 13; i++, save++) {
            id = obj->model[i];
            if (id != -1) {
                model = &HmfModelData[id];
                model->unk18 = save->attr;
                model->unk40 = save->motionTime;
                model->unk44 = save->motionSpeed;
                model->pos.x = save->pos.x;
                model->pos.y = save->pos.y;
                model->pos.z = save->pos.z;
                model->rot.x = save->rot.x;
                model->rot.y = save->rot.y;
                model->rot.z = save->rot.z;
                model->scale.x = save->scale.x;
                model->scale.y = save->scale.y;
                model->scale.z = save->scale.z;
            }
        }
        rockinRaceway_BoostFxPaused = 0;
    }
}

// Load the sparks thrown off by a spinning racer.
void rockinRaceway_SparksCreate(void) {
    HuSprite_Unk84_Struct *spr;
    HmfModel *hmf;
    RacewaySpark *spark;
    s16 sprite;
    s32 i;

    sprite = rockinRaceway_SpriteLoad(11);
    rockinRaceway_SprFiles->spark = sprite;
    spr = HuSprResGet(sprite);
    rockinRaceway_SparkObj = omAddObj(28, 0, 0, -1, rockinRaceway_SparksUpdate);
    rockinRaceway_Sparks = spark = HuMemAllocTag(0x300, 31000);
    for (i = 0; i < 16; i++, spark++) {
        if (i == 0) {
            spark->model = rockinRaceway_SprModelCreate(spr, &rockinRaceway_SparkColor);
        } else {
            spark->model = rockinRaceway_SprModelCopy(spr, rockinRaceway_Sparks->model, &rockinRaceway_SparkColor);
        }
        spark->active = 0;
        spark->frame = spark->frameSpeed = 0.0f;
        spark->pos.x = spark->pos.y = spark->pos.z = 0.0f;
        spark->vel.x = spark->vel.y = spark->vel.z = 0.0f;
        spark->scale.x = spark->scale.y = spark->scale.z = 0.0f;
        Hu3DModelAttrChange(spark->model, 4, 4);
        hmf = &HmfModelData[spark->model];
        hmf->unk40 = 0.0f;
    }
    rockinRaceway_SparkSaves = HuMemAllocTag(0x340, 31000);
    memset(rockinRaceway_SparkSaves, 0, 0x340);
    rockinRaceway_SparksPaused = 0;
}

// Move and animate the sparks.
void rockinRaceway_SparksUpdate(omObjData *obj) {
    HuSprite_Unk84_Struct *spr;
    RacewaySpark *spark;
    HmfModel *hmf;
    s32 i;

    if (rockinRaceway_SparksPaused != 0) {
        return;
    }
    spr = HuSprResGet(rockinRaceway_SprFiles->spark);
    spark = rockinRaceway_Sparks;
    for (i = 0; i < 16; i++, spark++) {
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
        rockinRaceway_SprModelFrameSet(spark->model, spr, (s32)spark->frame, &rockinRaceway_SparkColor);
        spark->frame += spark->frameSpeed;
        if ((s32)spark->frame >= spr->unk10) {
            spark->active = 0;
            spark->frame = 0.0f;
            hmf->unk18 |= 4;
        }
    }
}

// Start a free spark.
s32 rockinRaceway_SparkStart(Vec *pos, Vec *vel, Vec *scale, f32 speed) {
    HuSprite_Unk84_Struct *spr = HuSprResGet(rockinRaceway_SprFiles->spark);
    RacewaySpark *spark;
    HmfModel *model;
    s32 i;

    for (i = 0, spark = rockinRaceway_Sparks; i < 16; i++, spark++) {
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
        spark->frameSpeed = speed;
        spark->frame = 0.0f;
        rockinRaceway_SprModelFrameSet(spark->model, spr, 0, &rockinRaceway_SparkColor);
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

// Throw a spark from a spinning racer.
void rockinRaceway_RacerSpark(RacewaySpinState *state) {
    Vec pos;
    Vec dir;
    Vec scale;

    pos.x = state->pos.x;
    pos.z = state->pos.z;
    pos.y = state->pos.y + 20.0000002980232239;
    dir.x = -(sindf(state->yaw + state->spinAngle) * 100.0 * 0.100000001490116119);
    dir.z = -(cosdf(state->yaw + state->spinAngle) * 100.0 * 0.100000001490116119);
    dir.y = 1.0f;
    scale.x = scale.y = scale.z = 0.25f;
    rockinRaceway_SparkStart(&pos, &dir, &scale, 1.0f);
}

// Save and hide the sparks.
void rockinRaceway_SparksPause(void) {
    RacewaySparkSave *save;
    RacewaySpark *ref;
    HmfModel *model;
    s32 i;

    if (rockinRaceway_SparksPaused == 0) {
        save = rockinRaceway_SparkSaves;
        ref = rockinRaceway_Sparks;
        for (i = 0; i < 16; i++, ref++, save++) {
            if (ref->model != -1) {
                model = &HmfModelData[ref->model];
                save->active = ref->active;
                save->motionTime = model->unk40;
                save->attr = model->unk18;
                save->frame = ref->frame;
                save->frameSpeed = ref->frameSpeed;
                save->pos.x = model->pos.x;
                save->pos.y = model->pos.y;
                save->pos.z = model->pos.z;
                save->rot.x = model->rot.x;
                save->rot.y = model->rot.y;
                save->rot.z = model->rot.z;
                save->scale.x = model->scale.x;
                save->scale.y = model->scale.y;
                save->scale.z = model->scale.z;
                ref->active = 0;
                model->unk18 |= 4;
                model->unk40 = 0.0f;
            }
        }
        rockinRaceway_SparksPaused = 1;
    }
}

// Bring back the saved sparks.
void rockinRaceway_SparksResume(void) {
    RacewaySparkSave *save;
    RacewaySpark *ref;
    HmfModel *model;
    s32 i;

    if (rockinRaceway_SparksPaused != 0) {
        save = rockinRaceway_SparkSaves;
        ref = rockinRaceway_Sparks;
        for (i = 0; i < 16; i++, ref++, save++) {
            if (ref->model != -1) {
                model = &HmfModelData[ref->model];
                ref->active = save->active;
                model->unk18 = save->attr;
                ref->frame = save->frame;
                ref->frameSpeed = save->frameSpeed;
                model->pos.x = save->pos.x;
                model->pos.y = save->pos.y;
                model->pos.z = save->pos.z;
                model->rot.x = save->rot.x;
                model->rot.y = save->rot.y;
                model->rot.z = save->rot.z;
                model->scale.x = save->scale.x;
                model->scale.y = save->scale.y;
                model->scale.z = save->scale.z;
            }
        }
        rockinRaceway_SparksPaused = 0;
    }
}

// Add the course object.
void rockinRaceway_CourseAdd(void) {
    omObjData *obj = omAddObj(1, 24, 0, -1, rockinRaceway_CourseCreate);

    D_800EC1C0_minigame[D_800EBE28_minigame++] = obj;
}

// Load the course, the race order and time board pictures and the frame, then fade in.
void rockinRaceway_CourseCreate(omObjData *obj) {
    s16 group;
    s32 i;

    obj->func = (omObjFunc)rockinRaceway_CourseUpdate;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->model[0] = ModelRead(0x4D0000, 0x99);
    obj->model[1] = ModelRead(0x4D000A, 0xB9);
    obj->model[2] = ModelRead(0x4D000B, 0xB9);
    rockinRaceway_SprFiles->orderFaces = rockinRaceway_SpriteLoad(0x4D0010);
    rockinRaceway_SprFiles->digits = rockinRaceway_SpriteLoad(0x4D0011);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            obj->model[3] = rockinRaceway_SprQuadModelCreate(HuSprResGet(rockinRaceway_SprFiles->orderFaces), &rockinRaceway_OrderBoardQuad);
        } else {
            obj->model[i + 3] = rockinRaceway_SprModelCopy(HuSprResGet(rockinRaceway_SprFiles->orderFaces), obj->model[3], &rockinRaceway_BoardColor);
        }
    }
    for (i = 0; i < 12; i++) {
        if (i == 0) {
            obj->model[7] = rockinRaceway_SprQuadModelCreate(HuSprResGet(rockinRaceway_SprFiles->digits), &rockinRaceway_TimeBoardQuad);
        } else {
            obj->model[i + 7] = rockinRaceway_SprModelCopy(HuSprResGet(rockinRaceway_SprFiles->digits), obj->model[7], &rockinRaceway_BoardColor);
        }
    }
    rockinRaceway_OrderBoardUpdate(&obj->model[3], HuSprResGet(rockinRaceway_SprFiles->orderFaces), (s32)rockinRaceway_BoardNumbers);
    rockinRaceway_BoardNumbers[5] = rockinRaceway_RecordTime;
    rockinRaceway_TimeSplit(&rockinRaceway_BoardNumbers[4]);
    rockinRaceway_TimeBoardUpdate(&obj->model[7], HuSprResGet(rockinRaceway_SprFiles->digits), (s32)&rockinRaceway_BoardNumbers[4]);
    rockinRaceway_SprFiles->frame = rockinRaceway_SpriteLoad(0x4D000E);
    group = HuSprGrpCreate(1, 0);
    HuSprResSet(group, 0, rockinRaceway_SprFiles->frame, 0);
    HuSprAttrSet(group, 0, 0x4000);
    HuSprScaleSet(group, 0, 1.0f, 1.0f);
    HuSprPosSet(group, 0, 160, 120);
    HuSprPriSet(group, 0, 0xFFFF);
    HuSprAnmModeSet(group, 0, 0);
    WipeCreateIn(0xFF, 0x10);
}

// Does nothing.
void rockinRaceway_CourseUpdate(void) {
}

// Show the race order on the course's board.
void rockinRaceway_OrderBoardSet(s32 order) {
    omObjData *obj = D_800EC1C0_minigame[0];

    rockinRaceway_OrderBoardUpdate(&obj->model[3], HuSprResGet(rockinRaceway_SprFiles->orderFaces), order);
}

// Show the time and record on the course's board.
void rockinRaceway_TimeBoardSet(s32 times) {
    omObjData *obj = D_800EC1C0_minigame[0];

    rockinRaceway_TimeBoardUpdate(&obj->model[7], HuSprResGet(rockinRaceway_SprFiles->digits), times);
}

void rockinRaceway_BezierDir(f32, f32 *, f32 *, f32 *, f32 *);
void rockinRaceway_DirToAngles(Vec *, f32 *);
extern f32 *rockinRaceway_TrackPointTbl[];
extern s32 rockinRaceway_TrackPointNumTbl[];

// Build the four lanes from their points and scatter the computer's hints.
void rockinRaceway_TracksInit(void) {
    RacewayTrack *track;
    Vec dir;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 total;
    s32 next;
    s32 i;
    s32 j;

    rockinRaceway_Tracks = HuMemAllocTag(sizeof(RacewayTrack) * 4, 0x7918);
    for (i = 0, track = rockinRaceway_Tracks; i < 4; i++, track++) {
        track->no = i;
        track->endDist = track->length = 0.0f;
        track->points = rockinRaceway_TrackPointTbl[i];
        track->pointNum = rockinRaceway_TrackPointNumTbl[i];
        track->points[rockinRaceway_FinishSegTbl[i] * 3] = 340.0f;
        track->midPoints = HuMemAllocTag(track->pointNum * sizeof(Vec), 0x7918);
        track->segLength = HuMemAllocTag(track->pointNum * sizeof(f32), 0x7918);
        track->segStart = HuMemAllocTag((track->pointNum + 1) * sizeof(f32), 0x7918);
        track->segAngle = HuMemAllocTag(track->pointNum * sizeof(Vec), 0x7918);
        track->cpuHint = HuMemAllocTag(track->pointNum * sizeof(u16), 0x7918);
        memset(track->cpuHint, 0, 4);
        for (j = 0; j < 5; j++) {
            next = rand8() % rockinRaceway_FinishSegTbl[i];
            track->cpuHint[next] = 1;
        }
        for (j = 0; j < 3; j++) {
            next = rand8() % rockinRaceway_FinishSegTbl[i];
            track->cpuHint[next] = 2;
        }
        total = 0.0f;
        for (j = 0; j < track->pointNum; j++) {
            next = (j + 1) % track->pointNum;
            dx = track->points[next * 3] - track->points[j * 3];
            dy = track->points[next * 3 + 1] - track->points[j * 3 + 1];
            dz = track->points[next * 3 + 2] - track->points[j * 3 + 2];
            track->segLength[j] = sqrtf(dx * dx + dy * dy + dz * dz);
            track->segStart[j] = total;
            total += track->segLength[j];
            if (j < rockinRaceway_FinishSegTbl[i]) {
                track->length = total;
            }
            track->midPoints[j * 3] = track->points[j * 3] + dx * 0.5f;
            track->midPoints[j * 3 + 1] = track->points[j * 3 + 1] + dy * 0.5f;
            track->midPoints[j * 3 + 2] = track->points[j * 3 + 2] + dz * 0.5f;
            rockinRaceway_BezierDir(0.0f, &track->points[j * 3], &track->midPoints[j * 3], &track->points[next * 3], &dir.x);
            rockinRaceway_DirToAngles(&dir, &track->segAngle[j * 3]);
        }
        track->segStart[j] = total;
        track->endDist = total - track->segLength[j - 1];
    }
    rockinRaceway_ShortestTrack = rockinRaceway_Tracks->length;
    for (i = 1, track = rockinRaceway_Tracks + 1; i < 4; i++, track++) {
        if (rockinRaceway_ShortestTrack > track->length) {
            rockinRaceway_ShortestTrack = track->length;
        }
    }
}

// Position and angle at a distance along a lane.
f32 rockinRaceway_TrackPosGet(u16 track, f32 start, f32 dist, f32 step, s16 *index, f32 *ratio, Vec *pos, f32 *rot) {
    RacewayTrack *entry = &rockinRaceway_Tracks[track];
    f32 total;
    f32 d;
    f32 rest;
    f32 t;
    s32 next;
    s32 cur;
    s32 i;

    total = dist + step;
    if (total >= entry->endDist) {
        total = entry->endDist;
    } else if (total <= 0.0f) {
        total = 0.0f;
    }
    d = total + start;
    if (d >= entry->endDist) {
        d = entry->endDist;
    } else if (d <= 0.0f) {
        d = 0.0f;
    }
    rest = d;
    for (i = 0; i < entry->pointNum; i++) {
        if (d <= entry->segStart[i + 1]) {
            break;
        }
        rest = d - entry->segStart[i + 1];
    }
    if (i > entry->pointNum - 1) {
        i = entry->pointNum - 1;
    }
    if (index != NULL) {
        *index = i;
    }
    t = (rest != 0.0f && entry->segLength[i] != 0.0f) ? rest / entry->segLength[i] : 0.0f;
    if (ratio != NULL) {
        *ratio = t;
    }
    if (i < entry->pointNum - 1) {
        next = i + 1;
        cur = i;
    } else {
        next = 0;
        cur = i;
    }
    rockinRaceway_BezierVec(t, &entry->points[cur * 3], &entry->midPoints[cur * 3], &entry->points[next * 3], (f32 *)pos);
    rot[0] = rockinRaceway_AngleLerp(t, entry->segAngle[cur * 3], entry->segAngle[next * 3]);
    rot[1] = rockinRaceway_AngleLerp(t, entry->segAngle[cur * 3 + 1], entry->segAngle[next * 3 + 1]);
    return total;
}

// The computer's hint for a part of a lane.
s32 rockinRaceway_TrackCpuHintGet(u16 track, u16 index) {
    RacewayTrack *entry = &rockinRaceway_Tracks[track];

    return entry->cpuHint[index];
}

// Load a sprite file.
s32 rockinRaceway_SpriteLoad(s32 fileNo) {
    s16 sprite;
    void *data;

    data = DataRead(fileNo);
    sprite = HuSprResRead(data);
    DataClose(data);
    return sprite & 0xFFFF;
}

// Load the gauge and replay pictures.
void rockinRaceway_HudSpritesLoad(void) {
    s32 group;

    rockinRaceway_SprFiles->gauge = rockinRaceway_SpriteLoad(0x4D000F);
    rockinRaceway_SprFiles->replay = rockinRaceway_SpriteLoad(0x4D0012);
    rockinRaceway_SprFiles->gaugeBack = rockinRaceway_SpriteLoad(0x4D0013);
    group = HuSprGrpCreate(1, 0);
    rockinRaceway_ReplaySprGrp = group;
    HuSprPosSet(group, 0, 160, 60);
    HuSprResSet(group, 0, rockinRaceway_SprFiles->replay, 0);
    HuSprAnmModeSet(group, 0, 0);
    HuSprImageSet(group, 0, 0);
    HuSprAttrSet(group, 0, 0x9000);
}

typedef struct RockinRacewayGaugePos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} RockinRacewayGaugePos;
typedef struct RockinRacewayGauge {
    /* 0x00 */ s16 index;
    /* 0x02 */ s16 boostAnim;
    /* 0x04 */ s16 shownBoostAnim;
    /* 0x06 */ s16 x;
    /* 0x08 */ s16 y;
    /* 0x0A */ s16 offset[5];
} RockinRacewayGauge; // sizeof 0x14
extern RockinRacewayGaugePos rockinRaceway_GaugePosTbl[];
extern s32 rockinRaceway_FaceFileTbl[];
extern s16 rockinRaceway_GaugeGrps[];
extern RockinRacewayGauge rockinRaceway_Gauges[];
void rockinRaceway_GaugesUpdate(void);

// Create one racer's face and stamina gauge.
void rockinRaceway_GaugeCreate(s16 index, s16 chr) {
    s32 face = rockinRaceway_SpriteLoad(rockinRaceway_FaceFileTbl[chr]) & 0xFFFF;
    s32 x = rockinRaceway_GaugePosTbl[index].x;
    s32 y = rockinRaceway_GaugePosTbl[index].y;
    s32 group;
    s32 i;

    rockinRaceway_GaugeGrps[index] = group = HuSprGrpCreate(7, 0);
    rockinRaceway_Gauges[index].index = index;
    rockinRaceway_Gauges[index].y = y;
    rockinRaceway_Gauges[index].shownBoostAnim = 0;
    rockinRaceway_Gauges[index].boostAnim = 0;
    if (index & 1) {
        rockinRaceway_Gauges[index].x = x - 4;
    } else {
        rockinRaceway_Gauges[index].x = x + 46;
    }
    for (i = 0; i < 5; i++) {
        if (index & 1) {
            rockinRaceway_Gauges[index].offset[i] = x + (s16)(i * 8 - 20) - rockinRaceway_Gauges[index].x;
        } else {
            rockinRaceway_Gauges[index].offset[i] = x + (s16)(i * 8 + 30) - rockinRaceway_Gauges[index].x;
        }
    }
    for (i = 0; i < 7; i++) {
        if (i == 0) {
            if (index & 1) {
                HuSprPosSet(group, i, x - 42, y);
            } else {
                HuSprPosSet(group, i, x + 8, y);
            }
            HuSprResSet(group, i, face, 0);
        } else if (i == 6) {
            if (index & 1) {
                HuSprPosSet(group, i, x - 55, y);
            } else {
                HuSprPosSet(group, i, x - 5, y);
            }
            HuSprResSet(group, i, rockinRaceway_SprFiles->gaugeBack, 0);
            HuSprColorAlphaSet(group, i, 0, 0, 0, 160);
        } else {
            if (index & 1) {
                HuSprPosSet(group, i, x - 20, y);
            } else {
                HuSprPosSet(group, i, x + 30, y);
            }
            HuSprResSet(group, i, rockinRaceway_SprFiles->gauge, 0);
            x += 8;
        }
        HuSprAnmModeSet(group, i, 0);
        HuSprImageSet(group, i, 0);
        HuSprAttrSet(group, i, 0x1000);
        if (i != 6) {
            HuSprPriSet(group, i, 0xFFF0 - i);
        } else {
            HuSprPriSet(group, i, 0xFFFF);
        }
    }
    omSetStatBit(omAddObj(20, 0, 0, -1, rockinRaceway_GaugesUpdate), 0xA0);
}

// Update every gauge and show the replay picture.
void rockinRaceway_GaugesUpdate(void) {
    s32 i;
    RacewayRacer *racer;

    if (rockinRaceway_State == 5) {
        if (rockinRaceway_StateStep > 0 || rockinRaceway_StateFrame >= 2) {
            HuSprAttrReset(rockinRaceway_ReplaySprGrp, 0, 0x8000);
        } else {
            HuSprAttrSet(rockinRaceway_ReplaySprGrp, 0, 0x8000);
        }
    } else {
        HuSprAttrSet(rockinRaceway_ReplaySprGrp, 0, 0x8000);
    }
    if (rockinRaceway_State < 3) {
        for (i = 0, racer = rockinRaceway_Racers; i < 4; i++, racer++) {
            rockinRaceway_GaugeSet(racer->lane, racer->stamina * 100.0f, racer->state);
        }
        return;
    }
    for (i = 0; i < 4; i++) {
        rockinRaceway_GaugeSet(i, 0, 0xFFFF);
    }
}

// Draw one gauge's stamina and state.
void rockinRaceway_GaugeSet(s16 index, s16 gauge, u16 state) {
    s16 group = rockinRaceway_GaugeGrps[index];
    f32 scale;
    s32 i;
    s16 rest;

    if (state == 2) {
        if (rockinRaceway_Gauges[index].boostAnim++ > 30.0f) {
            rockinRaceway_Gauges[index].boostAnim = 30;
        }
        scale = rockinRaceway_Gauges[index].boostAnim / 30.0f;
        scale = rockinRaceway_Bezier(scale, 0.0f, 1.0f, 0.4f) + 1.0;
    } else {
        if (rockinRaceway_Gauges[index].boostAnim-- < 0) {
            rockinRaceway_Gauges[index].boostAnim = 0;
        }
        scale = rockinRaceway_Gauges[index].boostAnim / 30.0f;
        scale = scale * 0.4f + 1.0;
    }
    if (rockinRaceway_Gauges[index].boostAnim != rockinRaceway_Gauges[index].shownBoostAnim) {
        for (i = 0; i < 5; i++) {
            f32 x = rockinRaceway_Gauges[index].x + rockinRaceway_Gauges[index].offset[i] * scale;

            HuSprScaleSet(group, i + 1, scale, scale);
            HuSprPosSet(group, i + 1, x, rockinRaceway_Gauges[index].y);
            if (state == 2) {
                HuSprAttrSet(group, i + 1, 0x838);
            } else {
                HuSprAttrReset(group, i + 1, 0x838);
            }
        }
        rockinRaceway_Gauges[index].shownBoostAnim = rockinRaceway_Gauges[index].boostAnim;
    }
    switch (state) {
        case 1:
            if ((rockinRaceway_StateFrame & 1) && omPauseChk() + D_800D6A90_main == 0) {
                HuSprAttrSet(group, 0, 0x8000);
            } else {
                HuSprAttrReset(group, 0, 0x8000);
            }
            break;
        case 2:
            HuSprAttrReset(group, 0, 0x8000);
            if (!(rockinRaceway_StateFrame & 3)) {
                for (i = 0; i < 5; i++) {
                    HuSprAttrReset(group, i + 1, 0x8000);
                    HuSprImageSet(group, i + 1, 1);
                    HuSprAlphaSet(group, i + 1, 0x100);
                }
            } else {
                for (i = 0; i < 5; i++) {
                    HuSprAttrReset(group, i + 1, 0x8000);
                    HuSprImageSet(group, i + 1, 0);
                    HuSprAlphaSet(group, i + 1, 0x100);
                }
            }
            return;
        case 0xFFFF:
            for (i = 0; i < 7; i++) {
                HuSprAttrSet(group, i, 0x8000);
            }
            return;
        default:
            HuSprAttrReset(group, 0, 0x8000);
            break;
    }
    for (i = 0; i < 5; i++) {
        if (i * 20 < gauge) {
            HuSprAttrReset(group, i + 1, 0x8000);
            if (gauge >= (i + 1) * 20) {
                HuSprAlphaSet(group, i + 1, 0x100);
                HuSprImageSet(group, i + 1, 0);
            } else {
                rest = gauge % 20;
                HuSprAlphaSet(group, i + 1, rest * 0.05f * 256.0f);
                HuSprImageSet(group, i + 1, 0);
            }
        } else {
            HuSprAttrSet(group, i + 1, 0x8000);
        }
    }
}

// Create the two rows of time digits.
void rockinRaceway_TimerSpritesCreate(void) {
    s32 group;
    s32 i;
    s32 j;

    rockinRaceway_SprFiles->timer[0] = rockinRaceway_SpriteLoad(0x31);
    rockinRaceway_SprFiles->timer[1] = rockinRaceway_SpriteLoad(0x32);
    rockinRaceway_RecordPopTimer = 0;
    for (i = 0; i < 2; i++) {
        rockinRaceway_TimeSprGrps[i] = group = HuSprGrpCreate(8, 0);
        for (j = 0; j < 8; j++) {
            HuSprPosSet(group, j, rockinRaceway_TimeDigitXTbl[j], i * 12 + 28);
            HuSprResSet(group, j, rockinRaceway_SprFiles->timer[i], 0);
            HuSprImageSet(group, j, 0);
            HuSprAttrSet(group, j, 0x1000);
            HuSprAnmModeSet(group, j, 0);
        }
        HuSprImageSet(group, 2, 10);
        HuSprImageSet(group, 5, 11);
    }
}

// Draw the time and the record, popping the record when it is beaten.
void rockinRaceway_TimerSpritesUpdate(void) {
    f32 scale = 1.0f;
    s16 group;
    s32 i;
    s32 j;
    s32 *digits;

    if (rockinRaceway_State == 5) {
        for (i = 0; i < 2; i++) {
            group = rockinRaceway_TimeSprGrps[i];
            for (j = 0; j < 8; j++) {
                HuSprAttrSet(group, j, 0x8000);
            }
        }
        return;
    }
    digits = rockinRaceway_TimeDigits[0].min;
    for (i = 0; i < 2; i++) {
        group = rockinRaceway_TimeSprGrps[i];
        for (j = 0; j < 8; j++) {
            HuSprAttrReset(group, j, 0x8000);
        }
    }
    if (rockinRaceway_RecordPopTimer != 0) {
        scale = sindf(rockinRaceway_RecordPopTimer / 15.0f * 180.0f) + 1.0f;
        if (--rockinRaceway_RecordPopTimer == 1) {
            scale = 1.0f;
        }
    }
    for (i = 0; i < 2; i++) {
        group = rockinRaceway_TimeSprGrps[i];
        for (j = 0; j < 6; j++) {
            if (digits[i * 6 + j] >= 10) {
                digits[i * 6 + j] = 9;
            } else if (digits[i * 6 + j] < 0) {
                digits[i * 6 + j] = 0;
            }
            HuSprImageSet(group, rockinRaceway_TimeSprNoTbl[j], (s16)digits[i * 6 + j]);
        }
        if (rockinRaceway_RecordPopTimer != 0 && i == 1) {
            for (j = 0; j < 8; j++) {
                HuSprPosSet(group, j, (rockinRaceway_TimeDigitXTbl[j] - 156) * scale + 156.0f, i * 12 + 28);
                HuSprScaleSet(group, j, scale, scale);
            }
        }
    }
}

// Split two frame counts into minute, second and hundredth digits.
void rockinRaceway_TimeSplit(s32 *times) {
    s32 part[3];
    RacewayTime *time = rockinRaceway_TimeDigits;
    s32 i;

    for (i = 0; i < 2; i++) {
        part[0] = times[i] / 1800;
        times[i] -= part[0] * 1800;
        part[1] = times[i] / 30;
        times[i] -= part[1] * 30;
        part[2] = times[i] / 30.0f * 99.0f;
        time[i].min[0] = part[0] / 10;
        time[i].min[1] = part[0] - time[i].min[0] * 10;
        time[i].sec[0] = part[1] / 10;
        time[i].sec[1] = part[1] - time[i].sec[0] * 10;
        time[i].frac[0] = part[2] / 10;
        time[i].frac[1] = part[2] - time[i].frac[0] * 10;
    }
}

// Set the opening view and add the camera move object.
void rockinRaceway_CameraInit(void) {
    HuCamera *cam;
    s32 i;

    Center.x = rockinRaceway_StartView.center.x;
    Center.y = rockinRaceway_StartView.center.y;
    Center.z = rockinRaceway_StartView.center.z;
    CRot.x = rockinRaceway_StartView.rot.x;
    CRot.y = rockinRaceway_StartView.rot.y;
    CRot.z = rockinRaceway_StartView.rot.z;
    CZoom = rockinRaceway_StartView.zoom;
    rockinRaceway_CameraSave(0);
    rockinRaceway_CameraSave(1);
    rockinRaceway_CamEaseType = 0;
    rockinRaceway_CamMoving = 0;
    rockinRaceway_CamMoveFrames = 0;
    rockinRaceway_CamMoveTimer = 0;
    rockinRaceway_CamMoveObj = omAddObj(0x1F, 0, 0, -1, rockinRaceway_CameraMoveUpdate);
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

void rockinRaceway_CameraMoveTo(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 zoom, s32 time);
extern s32 rockinRaceway_CamTestMode;
extern s32 rockinRaceway_CamTestTextX;
extern s32 rockinRaceway_CamTestTextY;
extern s32 fontcolor;
extern s32 D_800EBE24_minigame;

// Move the camera with the first controller and print its values.
void rockinRaceway_CameraDebug(void) {
    f32 v[9] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    f32 spd;

    spd = 1.0f;
    switch (rockinRaceway_CamTestMode) {
        case 1:
            if ((u16)D_800CDA7C_main[0] & 0x8000) {
                spd = 8.0f;
            }
            if (D_800CDA7C_main[0] & 0x4000) {
                spd = 0.5f;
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
                v[3] = (f32)D_800D20A1_main[0] * 0.125 * spd;
                v[4] = (f32)D_800CBB6E_main[0] * 0.125 * spd;
                if (D_800CDA7C_main[0] & 0x200) {
                    v[0] = 2.0 * spd;
                }
                if (D_800CDA7C_main[0] & 0x100) {
                    v[0] = -(2.0 * spd);
                }
                if (D_800CDA7C_main[0] & 0x800) {
                    v[2] = -(2.0 * spd);
                }
                if (D_800CDA7C_main[0] & 0x400) {
                    v[2] = 2.0 * spd;
                }
                if (D_800CDA7C_main[0] & 8) {
                    v[1] = 2.0 * spd;
                }
                if (D_800CDA7C_main[0] & 4) {
                    v[1] = -(2.0 * spd);
                }
                if (D_800CDA7C_main[0] & 1) {
                    v[6] = 2.0 * spd;
                }
                if (D_800CDA7C_main[0] & 2) {
                    v[6] = -(2.0 * spd);
                }
                v[0] += Center.x;
                v[1] += Center.y;
                v[2] += Center.z;
                v[3] += CRot.x;
                v[4] += CRot.y;
                v[5] += CRot.z;
                v[6] += CZoom;
                rockinRaceway_CameraMoveTo(v[0], v[1], v[2], v[3], v[4], v[5], v[6], 1);
            }
            sprintf(D_800D5218_main, "CAMERA TEST_MODE");
            print8(rockinRaceway_CamTestTextX + 20, rockinRaceway_CamTestTextY + 80, D_800D5218_main);
            sprintf(D_800D5218_main, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", Center.x, Center.y, Center.z);
            print8(rockinRaceway_CamTestTextX + 20, rockinRaceway_CamTestTextY + 88, D_800D5218_main);
            sprintf(D_800D5218_main, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", CRot.x, CRot.y, CRot.z);
            print8(rockinRaceway_CamTestTextX + 20, rockinRaceway_CamTestTextY + 96, D_800D5218_main);
            sprintf(D_800D5218_main, " ZOOM   %3.3f ", CZoom);
            print8(rockinRaceway_CamTestTextX + 20, rockinRaceway_CamTestTextY + 104, D_800D5218_main);
            D_800EBE24_minigame = 0;
            break;
        case 2:
            if ((D_800CDA7C_main[0] & 0x100) || (D_800CDA7C_main[0] & 1)) {
                rockinRaceway_CamTestTextX++;
            }
            if (D_800CDA7C_main[0] & 0x202) {
                rockinRaceway_CamTestTextX--;
            }
            if (D_800CDA7C_main[0] & 0x404) {
                rockinRaceway_CamTestTextY++;
            }
            if (D_800CDA7C_main[0] & 0x808) {
                rockinRaceway_CamTestTextY--;
            }
            fontcolor = 8;
            sprintf(D_800D5218_main, "CAMERA TEST_MODE ");
            print8(rockinRaceway_CamTestTextX + 20, rockinRaceway_CamTestTextY + 80, D_800D5218_main);
            sprintf(D_800D5218_main, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", Center.x, Center.y, Center.z);
            print8(rockinRaceway_CamTestTextX + 20, rockinRaceway_CamTestTextY + 88, D_800D5218_main);
            sprintf(D_800D5218_main, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", CRot.x, CRot.y, CRot.z);
            print8(rockinRaceway_CamTestTextX + 20, rockinRaceway_CamTestTextY + 96, D_800D5218_main);
            sprintf(D_800D5218_main, " ZOOM   %3.3f ", CZoom);
            print8(rockinRaceway_CamTestTextX + 20, rockinRaceway_CamTestTextY + 104, D_800D5218_main);
            break;
        default:
            D_800EBE24_minigame = 1;
            break;
    }
    if (D_800D5558_main[0] & 0x10) {
        if (rockinRaceway_CamTestMode & 1) {
            osSyncPrintf("CAMERA TEST_MODE \n");
            osSyncPrintf(" CENTER X>%3.3f Y>%3.3f Z>%3.3f \n", Center.x, Center.y, Center.z);
            osSyncPrintf(" ROT    X>%3.3f Y>%3.3f Z>%3.3f \n", CRot.x, CRot.y, CRot.z);
            osSyncPrintf(" ZOOM   %3.3f \n\n", CZoom);
        }
        if (++rockinRaceway_CamTestMode >= 3) {
            rockinRaceway_CamTestMode = 0;
        }
    }
}

typedef struct RacewayCamKey {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 zoom;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
} RacewayCamKey; // sizeof 0x24
extern RacewayCamKey rockinRaceway_CamViews[];
void rockinRaceway_CameraApply(s32);
f32 rockinRaceway_AngleLerp(f32, f32, f32);

// Blend the camera from one saved view to another.
void rockinRaceway_CameraMoveUpdate(omObjData *obj) {
    f32 t;

    if (rockinRaceway_CamMoveFrames <= 0) {
        rockinRaceway_CameraApply(0);
        rockinRaceway_CamMoving = 0;
        return;
    }
    if (rockinRaceway_CamMoveTimer == 0) {
        Center.x = rockinRaceway_CamViews[0].center.x;
        Center.y = rockinRaceway_CamViews[0].center.y;
        Center.z = rockinRaceway_CamViews[0].center.z;
        CRot.x = rockinRaceway_CamViews[0].rot.x;
        CRot.y = rockinRaceway_CamViews[0].rot.y;
        CRot.z = rockinRaceway_CamViews[0].rot.z;
        CZoom = rockinRaceway_CamViews[0].zoom;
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
        rockinRaceway_CamMoveFrames = 0;
    } else {
        switch (rockinRaceway_CamEaseType) {
            case 0:
                t = (f32)rockinRaceway_CamMoveTimer / (f32)rockinRaceway_CamMoveFrames;
                break;
            case 1:
                t = (f32)rockinRaceway_CamMoveTimer / (f32)rockinRaceway_CamMoveFrames;
                t = sindf(t * 90.0f);
                break;
            default:
                t = (f32)rockinRaceway_CamMoveTimer / (f32)rockinRaceway_CamMoveFrames;
                t = sindf(t * 90.0f);
                t = t * t;
                break;
        }
        Center.x = rockinRaceway_Lerp(t, rockinRaceway_CamViews[0].center.x, rockinRaceway_CamViews[1].center.x);
        Center.y = rockinRaceway_Lerp(t, rockinRaceway_CamViews[0].center.y, rockinRaceway_CamViews[1].center.y);
        Center.z = rockinRaceway_Lerp(t, rockinRaceway_CamViews[0].center.z, rockinRaceway_CamViews[1].center.z);
        CRot.x = rockinRaceway_AngleLerp(t, rockinRaceway_CamViews[0].rot.x, rockinRaceway_CamViews[1].rot.x);
        CRot.y = rockinRaceway_AngleLerp(t, rockinRaceway_CamViews[0].rot.y, rockinRaceway_CamViews[1].rot.y);
        CRot.z = rockinRaceway_AngleLerp(t, rockinRaceway_CamViews[0].rot.z, rockinRaceway_CamViews[1].rot.z);
        CZoom = rockinRaceway_Lerp(t, rockinRaceway_CamViews[0].zoom, rockinRaceway_CamViews[1].zoom);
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
        if (rockinRaceway_CamMoveTimer > 0) {
            rockinRaceway_CamMoveTimer--;
        } else {
            rockinRaceway_CamMoveTimer++;
        }
    }
    rockinRaceway_CamMoving = 1;
    rockinRaceway_CameraApply(0);
}

// Save the camera into a view slot.
void rockinRaceway_CameraSave(s32 i) {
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
    rockinRaceway_CamViews[i].center.x = Center.x;
    rockinRaceway_CamViews[i].center.y = Center.y;
    rockinRaceway_CamViews[i].center.z = Center.z;
    rockinRaceway_CamViews[i].rot.x = CRot.x;
    rockinRaceway_CamViews[i].rot.y = CRot.y;
    rockinRaceway_CamViews[i].rot.z = CRot.z;
    rockinRaceway_CamViews[i].zoom = CZoom;
    rockinRaceway_CamViews[i].unk1C = rockinRaceway_CamViews[i].unk20 = 0.0f;
}

// Move the camera over some frames; 65535 keeps a value.
void rockinRaceway_CameraMoveTo(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 zoom, s32 time) {
    if (time > 0) {
        rockinRaceway_CamMoveTimer = time - 1;
        rockinRaceway_CamMoveFrames = time;
        if (x != 65535.0f) {
            rockinRaceway_CamViews[0].center.x = x;
        } else {
            rockinRaceway_CamViews[0].center.x = Center.x;
        }
        if (y != 65535.0f) {
            rockinRaceway_CamViews[0].center.y = y;
        } else {
            rockinRaceway_CamViews[0].center.y = Center.y;
        }
        if (z != 65535.0f) {
            rockinRaceway_CamViews[0].center.z = z;
        } else {
            rockinRaceway_CamViews[0].center.z = Center.z;
        }
        if (rx != 65535.0f) {
            rockinRaceway_CamViews[0].rot.x = rx;
        } else {
            rockinRaceway_CamViews[0].rot.x = CRot.x;
        }
        if (ry != 65535.0f) {
            rockinRaceway_CamViews[0].rot.y = ry;
        } else {
            rockinRaceway_CamViews[0].rot.y = CRot.y;
        }
        if (rz != 65535.0f) {
            rockinRaceway_CamViews[0].rot.z = rz;
        } else {
            rockinRaceway_CamViews[0].rot.z = CRot.z;
        }
        if (zoom != 65535.0f) {
            rockinRaceway_CamViews[0].zoom = zoom;
        } else {
            rockinRaceway_CamViews[0].zoom = CZoom;
        }
        rockinRaceway_CameraSave(1);
    }
}

// Stop the camera move object.
void rockinRaceway_CameraMoveStop(void) {
    rockinRaceway_CamMoveObj->func = NULL;
}

// Restart the camera move object.
void rockinRaceway_CameraMoveStart(void) {
    rockinRaceway_CameraSave(0);
    rockinRaceway_CameraSave(1);
    rockinRaceway_CamMoving = 0;
    rockinRaceway_CamMoveFrames = 0;
    rockinRaceway_CamMoveTimer = 0;
    rockinRaceway_CamMoveObj->func = rockinRaceway_CameraMoveUpdate;
}

// Add the object that keeps the racers in view.
void rockinRaceway_CameraFollowCreate(void) {
    HuCamera *cam;
    s32 i;

    rockinRaceway_CamPointNum = 0;
    rockinRaceway_CamPoints = HuMemAllocTag(0x100, 0x7918);
    rockinRaceway_CamFollowObj = omAddObj(0x1F, 0, 0, -1, rockinRaceway_CameraFollowUpdate);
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

// Add a point the camera should keep in view.
void rockinRaceway_CameraPointAdd(Vec *pos, f32 w) {
    if (rockinRaceway_CamFollowObj != NULL && rockinRaceway_CamPointNum < 16) {
        rockinRaceway_CamPoints[rockinRaceway_CamPointNum][0] = pos->x;
        rockinRaceway_CamPoints[rockinRaceway_CamPointNum][1] = pos->y;
        rockinRaceway_CamPoints[rockinRaceway_CamPointNum][2] = pos->z;
        rockinRaceway_CamPoints[rockinRaceway_CamPointNum][3] = w;
        rockinRaceway_CamPointNum++;
    }
}

// Add two points around a racer to the camera's view.
void rockinRaceway_CameraRacerAdd(RacewayPosView *p, f32 weight) {
    Vec v;

    v.x = p->x + 100.0;
    v.y = p->y + 100.0;
    v.z = p->z;
    rockinRaceway_CameraPointAdd(&v, weight);
    v.x = p->x - 100.0;
    v.y = p->y - 100.0;
    v.z = p->z;
    rockinRaceway_CameraPointAdd(&v, weight);
}

// Center of the points to keep in view.
void rockinRaceway_CameraFocusCalc(void) {
    f32 max[4];
    f32 min[4];
    s32 i;
    s32 j;
    f32 *pos;

    if (rockinRaceway_CamPointNum > 0) {
        for (i = 0; i < 4; i++) {
            rockinRaceway_CamFocus.center[i] = 0.0f;
        }
        for (i = 0; i < rockinRaceway_CamPointNum; i++) {
            rockinRaceway_CamFocus.center[3] += rockinRaceway_CamPoints[i][3];
        }
        for (i = 0; i < 3; i++) {
            max[i] = rockinRaceway_CamPoints[0][i];
        }
        for (i = 0; i < 3; i++) {
            min[i] = rockinRaceway_CamPoints[0][i];
        }
        for (i = 1; i < rockinRaceway_CamPointNum; i++) {
            pos = rockinRaceway_CamPoints[i];
            for (j = 0; j < 3; j++) {
                if (max[j] < pos[j]) {
                    max[j] = pos[j];
                }
            }
        }
        for (i = 1; i < rockinRaceway_CamPointNum; i++) {
            pos = rockinRaceway_CamPoints[i];
            for (j = 0; j < 3; j++) {
                if (min[j] > pos[j]) {
                    min[j] = pos[j];
                }
            }
        }
        for (i = 0; i < 3; i++) {
            rockinRaceway_CamFocus.center[i] = (max[i] + min[i]) * 0.5f;
        }
        if (rockinRaceway_CamFocus.center[3] >= 1.0f) {
            rockinRaceway_CamFocus.center[3] = 1.0f;
        }
    } else {
        rockinRaceway_CamFocus.center[0] = Center.x;
        rockinRaceway_CamFocus.center[1] = Center.y;
        rockinRaceway_CamFocus.center[2] = Center.z;
        rockinRaceway_CamFocus.center[3] = 0.0f;
    }
}

// Move and zoom the camera to keep the points in view.
void rockinRaceway_CameraFollowUpdate(omObjData *obj) {
    f32 ratio[2];
    f32 max;
    f32 scale;
    s32 i;

    max = 0.0f;
    rockinRaceway_CameraFocusCalc();
    Center.x = rockinRaceway_Lerp(rockinRaceway_CamFocus.center[3], Center.x, rockinRaceway_CamFocus.center[0]);
    Center.y = rockinRaceway_Lerp(rockinRaceway_CamFocus.center[3], Center.y, rockinRaceway_CamFocus.center[1]);
    Center.z = rockinRaceway_Lerp(rockinRaceway_CamFocus.center[3], Center.z, rockinRaceway_CamFocus.center[2]);
    rockinRaceway_CameraApply(0);
    for (i = 0; i < rockinRaceway_CamPointNum; i++) {
        rockinRaceway_ScreenPosGet(0, (Vec *)rockinRaceway_CamPoints[i], NULL, ratio);
        if (fabs(ratio[0]) > max) {
            max = fabs(ratio[0]);
        }
        if (fabs(ratio[1]) > max) {
            max = fabs(ratio[1]);
        }
    }
    if (max != 0.0f) {
        scale = max / 0.8f;
    } else {
        scale = 1.0f;
    }
    rockinRaceway_CamFocus.zoom = scale * CZoom;
    if (rockinRaceway_State == 2) {
        if (rockinRaceway_CamFocus.zoom < 1500.0f) {
            rockinRaceway_CamFocus.zoom = 1500.0f;
        } else if (rockinRaceway_CamFocus.zoom >= 5000.0f) {
            rockinRaceway_CamFocus.zoom = 5000.0f;
        }
    } else {
        if (rockinRaceway_CamFocus.zoom < 1000.0f) {
            rockinRaceway_CamFocus.zoom = 1000.0f;
        } else if (rockinRaceway_CamFocus.zoom >= 5000.0f) {
            rockinRaceway_CamFocus.zoom = 5000.0f;
        }
    }
    CZoom = rockinRaceway_Lerp(rockinRaceway_CamFocus.center[3] * 0.5f, CZoom, rockinRaceway_CamFocus.zoom);
    CRot.x = rockinRaceway_AngleStep(318.38f, CRot.x, 10.0f);
    CRot.y = rockinRaceway_AngleStep(0.0f, CRot.y, 10.0f);
    rockinRaceway_CamPointNum = 0;
}

// Stop following.
void rockinRaceway_CameraFollowStop(void) {
    rockinRaceway_CamFollowObj->func = NULL;
}

// Follow again.
void rockinRaceway_CameraFollowStart(void) {
    rockinRaceway_CamPointNum = 0;
    rockinRaceway_CamFollowObj->func = rockinRaceway_CameraFollowUpdate;
}

// Set the camera from the target, angles and distance.
void rockinRaceway_CameraApply(s32 camIndex) {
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

// Screen position of a point.
void rockinRaceway_ScreenPosGet(s32 cam, Vec *pos, f32 *screen, f32 *ratio) {
    RacewayMtx view;
    RacewayMtx mtx;
    HuCamera *camera = &gCameraList[cam];
    Mtx *m = &mtx.m;
    f32 x;
    f32 y;
    f32 w;
    f32 z;
    f32 s;
    f32 c;
    f32 sx;
    f32 sy;

    guLookAt(&view.m, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x, camera->up.y, camera->up.z);
    HuMtxTrans(m, pos->x, pos->y, pos->z);
    guMtxCatL(m, &view.m, m);
    x = RR_FIX(mtx, 3, 0);
    y = RR_FIX(mtx, 3, 1);
    z = RR_FIX(mtx, 3, 2);
    s = sindf(gCameraList[cam].fov[0] / 2.0);
    c = cosdf(gCameraList[cam].fov[0] / 2.0);
    z *= s;
    z /= c;
    w = __builtin_fabsf(z);
    if (w != 0.0) {
        sx = camera->viewports[D_800D418E_main].vp.vscale[0] / 4.0 * x / w / (4.0f / 3.0f);
        sy = camera->viewports[D_800D418E_main].vp.vscale[1] / 4.0 * -y / w;
        if (screen != NULL) {
            screen[0] = (s16)(sx + camera->viewports[D_800D418E_main].vp.vtrans[0] * 0.25f);
            screen[1] = (s16)(sy + camera->viewports[D_800D418E_main].vp.vtrans[1] * 0.25f);
            screen[2] = w;
        }
        if (ratio != NULL) {
            ratio[0] = sx / 160.0f;
            ratio[1] = sy / 120.0f;
        }
    } else {
        screen[0] = screen[1] = screen[2] = 0.0f;
    }
}

// Allocate the last 30 frames kept for the replay.
void rockinRaceway_HistoryInit(void) {
    rockinRaceway_History = HuMemAllocTag(0xBBF8, 0x7918);
    memset(rockinRaceway_History, 0, 0xBBF8);
    rockinRaceway_HistoryNum = 0;
    rockinRaceway_HistoryNext = 0;
}

// Record this frame.
void rockinRaceway_HistoryRecord(void) {
    RacewayFrame *entry = &rockinRaceway_History[rockinRaceway_HistoryNext];
    RacewayCarFrame *car;
    RacewayFxFrame *course;
    RacewaySparkSave *save;
    RacewaySpark *spark;
    RacewayRacer *racer;
    HmfModel *model;
    s32 i;

    entry->time = rockinRaceway_RaceTime;
    for (i = 0; i < 4; i++) {
        entry->order[i] = rockinRaceway_RaceOrder[i];
    }
    for (i = 0; i < 4; i++) {
        racer = (RacewayRacer *)rockinRaceway_ObjGetData(D_800EC598_minigame[i]);
        car = &entry->cars[i];
        car->x = D_800EC598_minigame[i]->trans.x;
        car->y = D_800EC598_minigame[i]->trans.y;
        car->z = D_800EC598_minigame[i]->trans.z;
        car->rotX = D_800EC598_minigame[i]->rot.x;
        car->rotY = D_800EC598_minigame[i]->rot.y;
        car->rotZ = D_800EC598_minigame[i]->rot.z;
        car->scale.x = D_800EC598_minigame[i]->scale.x;
        car->scale.y = D_800EC598_minigame[i]->scale.y;
        car->scale.z = D_800EC598_minigame[i]->scale.z;
        car->speed = racer->speed;
        car->bobAngle = racer->bobAngle;
    }
    course = entry->fx;
    for (i = 1; i < 13; i++, course++) {
        if (rockinRaceway_BoostFxObj->model[i] != -1) {
            model = &HmfModelData[rockinRaceway_BoostFxObj->model[i]];
            course->attr = model->unk18;
            course->motionTime = model->unk40;
            course->unk08 = 0;
            course->pos.x = model->pos.x;
            course->pos.y = model->pos.y;
            course->pos.z = model->pos.z;
            course->rot.x = model->rot.x;
            course->rot.y = model->rot.y;
            course->rot.z = model->rot.z;
            course->scale.x = model->scale.x;
            course->scale.y = model->scale.y;
            course->scale.z = model->scale.z;
        }
    }
    save = entry->spark;
    spark = rockinRaceway_Sparks;
    for (i = 0; i < 16; i++, save++, spark++) {
        if (spark->model != -1) {
            model = &HmfModelData[spark->model];
            save->active = spark->active;
            save->motionTime = (u32)model->unk40;
            save->attr = model->unk18;
            save->frame = spark->frame;
            save->frameSpeed = spark->frameSpeed;
            save->pos.x = model->pos.x;
            save->pos.y = model->pos.y;
            save->pos.z = model->pos.z;
            save->rot.x = model->rot.x;
            save->rot.y = model->rot.y;
            save->rot.z = model->rot.z;
            save->scale.x = model->scale.x;
            save->scale.y = model->scale.y;
            save->scale.z = model->scale.z;
        }
    }
    rockinRaceway_HistoryNum++;
    rockinRaceway_HistoryNext++;
    if (rockinRaceway_HistoryNext >= 30) {
        rockinRaceway_HistoryNext -= 30;
    }
}

// A recorded frame, oldest first.
RacewayFrame *rockinRaceway_HistoryGet(s32 index) {
    if (index >= rockinRaceway_HistoryNum || index >= 30) {
        return NULL;
    }
    if (rockinRaceway_HistoryNum >= 30) {
        index += rockinRaceway_HistoryNext;
    }
    if (index >= 30) {
        index -= 30;
    }
    return &rockinRaceway_History[index];
}

// Put racers and effects where they were in a recorded frame.
void rockinRaceway_ReplayShow(s32 no) {
    s32 times[2];
    RacewayFrame *entry;
    RacewayFrame *prevEntry;
    RacewayCarFrame *car;
    RacewayCarFrame *prev;
    RacewayCarFrame *prev2;
    RacewayFxFrame *course;
    RacewayFxFrame *prevCourse;
    RacewaySparkSave *save;
    RacewaySparkSave *prevSave;
    RacewaySpark *spark;
    HmfModel *model;
    omObjData *obj;
    f32 t;
    s32 i;
    s32 j;

    if (rockinRaceway_ReplayFrameNo != no) {
        rockinRaceway_ReplayFrameNo = no;
        rockinRaceway_ReplaySubFrame = 0;
    } else {
        rockinRaceway_ReplaySubFrame++;
    }
    t = rockinRaceway_ReplaySubFrame / 4.5f;
    if (t >= 1.0f) {
        t = 1.0f;
    } else if (t <= 0.0f) {
        t = 0.0f;
    }
    entry = rockinRaceway_HistoryGet(no);
    times[0] = entry->time;
    times[1] = rockinRaceway_RecordTime;
    rockinRaceway_TimeSplit(times);
    rockinRaceway_OrderBoardSet((s32)entry->order);
    rockinRaceway_TimeBoardSet((s32)times);
    for (i = 0; i < 4; i++) {
        car = &entry->cars[i];
        obj = D_800EC598_minigame[i];
        if (no - 1 < 0) {
            prev = car;
        } else {
            prevEntry = rockinRaceway_HistoryGet(no - 1);
            prev = &prevEntry->cars[i];
        }
        obj->trans.x = rockinRaceway_Lerp(t, prev->x, car->x);
        obj->trans.y = rockinRaceway_Lerp(t, prev->y, car->y);
        obj->trans.z = rockinRaceway_Lerp(t, prev->z, car->z);
        obj->rot.x = rockinRaceway_AngleLerp(t, prev->rotX, car->rotX);
        obj->rot.y = rockinRaceway_AngleLerp(t, prev->rotY, car->rotY);
        obj->rot.z = rockinRaceway_AngleLerp(t, prev->rotZ, car->rotZ);
        obj->scale.x = rockinRaceway_Lerp(t, prev->scale.x, car->scale.x);
        obj->scale.y = rockinRaceway_Lerp(t, prev->scale.y, car->scale.y);
        obj->scale.z = rockinRaceway_Lerp(t, prev->scale.z, car->scale.z);
    }
    if (rockinRaceway_ReplayOn != 0) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 2; j++) {
                if (no - (j + 1) < 0) {
                    prev = &entry->cars[i];
                } else {
                    prevEntry = rockinRaceway_HistoryGet(no - (j + 2));
                    prev = &prevEntry->cars[i];
                }
                if (no - (j + 2) < 0) {
                    prev2 = prev;
                } else {
                    prevEntry = rockinRaceway_HistoryGet(no - (j + 3));
                    prev2 = &prevEntry->cars[i];
                }
                model = &HmfModelData[D_800EC598_minigame[i]->model[j + 3]];
                if (rockinRaceway_AfterImages[j].entry[i].saved != 0) {
                    if (rockinRaceway_AfterImages[j].entry[i].holdTime != 0) {
                        model->pos.x = rockinRaceway_AfterImages[j].entry[i].trans.x;
                        model->pos.y = rockinRaceway_AfterImages[j].entry[i].trans.y;
                        model->pos.z = rockinRaceway_AfterImages[j].entry[i].trans.z;
                        model->rot.x = rockinRaceway_AfterImages[j].entry[i].rot.x;
                        model->rot.y = rockinRaceway_AfterImages[j].entry[i].rot.y;
                        model->rot.z = rockinRaceway_AfterImages[j].entry[i].rot.z;
                        model->scale.x = rockinRaceway_AfterImages[j].entry[i].scale.x;
                        model->scale.y = rockinRaceway_AfterImages[j].entry[i].scale.y;
                        model->scale.z = rockinRaceway_AfterImages[j].entry[i].scale.z;
                        rockinRaceway_AfterImages[j].entry[i].holdTime--;
                    } else {
                        model->pos.x = rockinRaceway_Lerp(t, prev2->x, prev->x);
                        model->pos.y = rockinRaceway_Lerp(t, prev2->y, prev->y);
                        model->pos.z = rockinRaceway_Lerp(t, prev2->z, prev->z);
                        model->rot.x = rockinRaceway_AngleLerp(t, prev2->rotX, prev->rotX);
                        model->rot.y = rockinRaceway_AngleLerp(t, prev2->rotY, prev->rotY);
                        model->rot.z = rockinRaceway_AngleLerp(t, prev2->rotZ, prev->rotZ);
                        model->scale.x = rockinRaceway_Lerp(t, prev2->scale.x, prev->scale.x);
                        model->scale.y = rockinRaceway_Lerp(t, prev2->scale.y, prev->scale.y);
                        model->scale.z = rockinRaceway_Lerp(t, prev2->scale.z, prev->scale.z);
                    }
                }
            }
        }
    }
    if (no - 1 < 0) {
        prevEntry = entry;
    } else {
        prevEntry = rockinRaceway_HistoryGet(no - 1);
    }
    course = entry->fx;
    prevCourse = prevEntry->fx;
    for (i = 1; i < 13; i++, course++, prevCourse++) {
        if (rockinRaceway_BoostFxObj->model[i] != -1) {
            model = &HmfModelData[rockinRaceway_BoostFxObj->model[i]];
            model->unk18 = course->attr;
            model->unk40 = rockinRaceway_Lerp(t, prevCourse->motionTime, course->motionTime);
            model->unk44 = 0.0f;
            model->pos.x = course->pos.x;
            model->pos.y = course->pos.y;
            model->pos.z = course->pos.z;
            model->rot.x = course->rot.x;
            model->rot.y = course->rot.y;
            model->rot.z = course->rot.z;
            model->scale.x = course->scale.x;
            model->scale.y = course->scale.y;
            model->scale.z = course->scale.z;
        }
    }
    save = entry->spark;
    prevSave = prevEntry->spark;
    spark = rockinRaceway_Sparks;
    for (i = 0; i < 16; i++, spark++, save++, prevSave++) {
        if (spark->model != -1) {
            model = &HmfModelData[spark->model];
            spark->active = save->active;
            model->unk18 = save->attr;
            spark->frame = save->frame;
            spark->frameSpeed = save->frameSpeed;
            rockinRaceway_SprModelFrameSet(spark->model, HuSprResGet(rockinRaceway_SprFiles->spark), spark->frame, &rockinRaceway_SparkColor);
            if (prevSave->active != 0) {
                model->pos.x = rockinRaceway_Lerp(t, prevSave->pos.x, save->pos.x);
                model->pos.y = rockinRaceway_Lerp(t, prevSave->pos.y, save->pos.y);
                model->pos.z = rockinRaceway_Lerp(t, prevSave->pos.z, save->pos.z);
            } else {
                model->pos.x = save->pos.x;
                model->pos.y = save->pos.y;
                model->pos.z = save->pos.z;
            }
            model->rot.x = save->rot.x;
            model->rot.y = save->rot.y;
            model->rot.z = save->rot.z;
            model->scale.x = save->scale.x;
            model->scale.y = save->scale.y;
            model->scale.z = save->scale.z;
        }
    }
}

// Move the recorded winner ahead and the others back so the replay is clear.
void rockinRaceway_ReplayAdjust(s32 no) {
    RacewayCarFrame *entry;
    RacewayRacer *racer;
    s32 ofs;
    s32 i;
    s32 j;

    for (i = 0; i < 30; i++) {
        for (j = 0; j < 4; j++) {
            entry = &rockinRaceway_HistoryGet(i)->cars[j];
            if (j == no) {
                entry->x -= 200.0 * 0.1f;
                entry->x += i / 30.0f * (400.0 * 0.1f);
            } else {
                entry->x -= 200.0 * 0.1f;
            }
        }
    }
    for (j = 0; j < 4; j++) {
        racer = (RacewayRacer *)rockinRaceway_ObjGetData(D_800EC598_minigame[j]);
        if (no == j) {
            racer->dist += 200.0 * 0.1f;
        } else {
            racer->dist -= 200.0 * 0.1f;
        }
    }
    entry = &rockinRaceway_HistoryGet(29)->cars[no];
    ofs = 90.0f - entry->bobAngle;
    for (i = 0; i < 30; i++) {
        entry = &rockinRaceway_HistoryGet(i)->cars[no];
        entry->bobAngle += ofs;
        if (entry->bobAngle > 360.0f) {
            entry->bobAngle -= 360.0f;
        } else if (entry->bobAngle < 0.0f) {
            entry->bobAngle += 360.0f;
        }
        entry->rotX = sindf(entry->bobAngle) * entry->speed * 30.0f;
    }
}

// Allocate the delayed sound list.
void rockinRaceway_SfxQueueInit(void) {
    RacewaySfxEntry *entry;
    s32 i;

    rockinRaceway_SfxQueue = HuMemAllocTag(16 * sizeof(RacewaySfxEntry), 31000);
    entry = rockinRaceway_SfxQueue;
    memset(entry, 0, 16 * sizeof(RacewaySfxEntry));
    for (i = 0; i < 16; i++, entry++) {
        entry->sfxId = -1;
    }
}

// Play a sound after a delay.
s32 rockinRaceway_SfxQueueAdd(s32 sfxId, s32 delay, s32 kind, s32 playerNo) {
    RacewaySfxEntry *entry = rockinRaceway_SfxQueue;
    s32 i;

    for (i = 0; i < 16; i++, entry++) {
        if (entry->sfxId == -1) {
            break;
        }
    }
    if (i >= 16) {
        return -1;
    }
    entry->sfxId = sfxId;
    entry->delay = delay;
    entry->kind = kind;
    entry->playerNo = playerNo;
    return i;
}

// Count down and play the delayed sounds.
void rockinRaceway_SfxQueueUpdate(void) {
    RacewaySfxEntry *entry = rockinRaceway_SfxQueue;
    s32 i;

    for (i = 0; i < 16; i++, entry++) {
        if (entry->sfxId == -1) {
            continue;
        }
        if (entry->delay <= 0) {
            switch (entry->kind) {
                case 0:
                    HuAudFXPlay(entry->sfxId);
                    break;
                case 1:
                    HuAudFXPlayPlayerChecked(entry->sfxId, entry->playerNo);
                    break;
                case 2:
                    CharFXPlay(entry->sfxId, GwPlayer[(s16)(entry->playerNo % 4)].chr);
                    break;
                default:
                    HuAudFXPlayPlayerChecked(GwPlayer[(s16)(entry->playerNo % 4)].chr + entry->sfxId + 1, entry->playerNo);
                    break;
            }
            entry->sfxId = -1;
        }
        entry->delay--;
    }
}

// Signed difference of two angles.
f32 rockinRaceway_AngleDiff(f32 a, f32 b) {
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

f64 fmod(f64, f64);

// Turn one angle toward another by at most a step.
f32 rockinRaceway_AngleStep(f32 target, f32 angle, f32 step) {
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
    d = fmod(target - angle + 360.0, 360.0);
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
f32 rockinRaceway_Lerp(f32 t, f32 from, f32 to) {
    return from + (t * (to - from));
}

// Blend between two angles.
f32 rockinRaceway_AngleLerp(f32 t, f32 from, f32 to) {
    return rockinRaceway_AngleStep(to, from, __builtin_fabsf(rockinRaceway_AngleDiff(to, from) * t));
}

// Point on a quadratic curve.
f32 rockinRaceway_Bezier(f32 t, f32 p0, f32 p1, f32 p2) {
    f32 inv;

    inv = (f32)(1.0 - (f64)t);
    return (f32)((f64)(inv * inv * p0) + (2.0 * (f64)(inv * t * p1)) + (f64)(t * t * p2));
}

// Point on a quadratic curve in three dimensions.
void rockinRaceway_BezierVec(f32 t, f32 *p0, f32 *p1, f32 *p2, f32 *out) {
    s32 i;

    for (i = 0; i < 3; i++) {
        *out++ = rockinRaceway_Bezier(t, *p0++, *p1++, *p2++);
    }
}

// Slope of a quadratic curve.
f32 rockinRaceway_BezierSlope(f32 t, f32 p0, f32 p1, f32 p2) {
    return (f32)(2.0 * ((((f64)t - 1.0) * (f64)p0) + ((1.0 - (2.0 * (f64)t)) * (f64)p1) + (f64)(t * p2)));
}

// Unit direction of a quadratic curve.
void rockinRaceway_BezierDir(f32 t, f32 *a, f32 *b, f32 *c, f32 *out) {
    f32 v[3];
    f32 len;
    s32 i;

    for (i = 0; i < 3; i++) {
        v[i] = rockinRaceway_BezierSlope(t, *a++, *b++, *c++);
    }
    len = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (len != 0.0f) {
        len = 1.0 / len;
        for (i = 0; i < 3; i++) {
            *out++ = len * v[i];
        }
    } else {
        *out++ = 0.0f;
        *out++ = 0.0f;
        *out = 1.0f;
    }
}

// Angle of x and y, 0 to 360 degrees.
f32 rockinRaceway_Atan2Deg(f32 x, f32 y) {
    f32 angle = atan2df(y, x);

    if (angle < 0.0) {
        angle += 360.0;
    } else if (angle >= 360.0) {
        angle -= 360.0;
    }
    return angle;
}

// Pitch and yaw of a direction.
void rockinRaceway_DirToAngles(Vec *dir, f32 *out) {
    f32 xz = sqrtf(dir->x * dir->x + dir->z * dir->z);

    *out++ = rockinRaceway_Atan2Deg(xz, -dir->y);
    *out++ = rockinRaceway_Atan2Deg(dir->z, dir->x);
    *out = 0.0f;
}

// Store a pointer in an object's work bytes.
void rockinRaceway_ObjSetData(omObjData *obj, u32 data) {
    obj->work[0] = data >> 24;
    obj->work[1] = (data >> 16) & 0xFF;
    obj->work[2] = (data >> 8) & 0xFF;
    obj->work[3] = data & 0xFF;
}

// Read that pointer back.
u32 rockinRaceway_ObjGetData(omObjData *obj) {
    RockinRacewayColor color;

    color.c.r = obj->work[0];
    color.c.g = obj->work[1];
    color.c.b = obj->work[2];
    color.c.a = obj->work[3];
    return color.rgba;
}

// Make a model that shows a sprite picture.
s32 rockinRaceway_SprModelCreate(HuSprite_Unk84_Struct *spr, RGBA *color) {
    HmfData *hmf;
    Gfx *buf;
    Gfx *gfx;
    s32 size;
    s32 id;
    s32 fmt;
    s32 i;

    buf = gfx = HuMemAlloc(0x10000);
    id = Hu3DDisplayListModelCreate(0x18C1, buf, 4);
    hmf = HmfModelData[id].hmf;
    hmf->unk60->unk50 |= 0x71010000;
    HuMemFree(hmf->unk3C);
    hmf->unk3C = HuMemAllocTag(0x18, D_800CDD6A_main);
    rockinRaceway_SprModelGfxBuild(spr, hmf, 1.0f, 0, 0);
    gSPDisplayList(gfx++, osVirtualToPhysical(rockinRaceway_SprModelSetupDl));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_TEXTURE_GEN_LINEAR);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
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
s32 rockinRaceway_SprModelCopy(HuSprite_Unk84_Struct *spr, u16 modelId, RGBA *color) {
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
void rockinRaceway_SprModelFrameSet(u16 modelId, HuSprite_Unk84_Struct *spr, u16 frame, RGBA *color) {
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
s32 rockinRaceway_SprModelGfxBuild(HuSprite_Unk84_Struct *spr, HmfData *hmf, f32 scale, u16 x, u16 y) {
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

// Make a sprite model on four given corners.
s32 rockinRaceway_SprQuadModelCreate(HuSprite_Unk84_Struct *spr, RacewayVtxQuad *quad) {
    HmfData *hmf;
    Gfx *buf;
    Gfx *gfx;
    s32 size;
    s32 model;
    s32 fmt;
    s32 i;

    buf = gfx = (Gfx *)HuMemAlloc(0x10000);
    model = Hu3DDisplayListModelCreate(0x4C1, buf, 4);
    hmf = HmfModelData[model].hmf;
    hmf->unk60->unk50 |= 0x01000000;
    HuMemFree(hmf->unk3C);
    hmf->unk3C = (HmfModelData_Unk64_Unk3C_Struct *)HuMemAllocTag(0x18, D_800CDD6A_main);
    for (i = 0; i < D_800D1FF0_main; i++) {
        hmf->unk44[i] = (Vtx *)HuMemAllocTag(0x40, hmf->unk0E);
        *(RacewayVtxQuad *)hmf->unk44[i] = *quad;
    }
    gSPDisplayList(gfx++, osVirtualToPhysical(rockinRaceway_SprModelSetupDl));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_TEXTURE_GEN_LINEAR);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    if (spr->unk18 & 0x8000) {
        gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
    } else {
        gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    }
    gSPSegment(gfx++, 0x01, osVirtualToPhysical(hmf->unk44[0]));
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)buf;
    hmf->unk3C->unk10 = (Gfx *)HuMemAllocTag(size, hmf->unk0E);
    bcopy(buf, hmf->unk3C->unk10, size);
    HuMemFree(buf);

    buf = gfx = (Gfx *)HuMemAlloc(0x10000);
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
    gSPVertex(gfx++, 0x01000000, 4, 0);
    gSP2Triangles(gfx++, 0, 1, 2, 0, 1, 3, 2, 0);
    gSPClearGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)buf;
    hmf->unk3C->unk14 = (Gfx *)HuMemAllocTag(size, hmf->unk0E);
    bcopy(buf, hmf->unk3C->unk14, size);
    HuMemFree(buf);

    for (i = 0; i < D_800D1FF0_main; i++) {
        gfx = hmf->unk3C->unk00[i + 1] = (Gfx *)HuMemAllocTag(0x200, hmf->unk0E);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x02, osVirtualToPhysical(spr->unk00->unk00));
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->unk3C->unk10));
        gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
        gDPPipeSync(gfx++);
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->unk3C->unk14));
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
    hmf->unk3C->unk00[0] = hmf->unk3C->unk00[D_800D2008_main + 1];
    return model;
}

extern RGBA rockinRaceway_OrderSprColor;
extern Vec rockinRaceway_OrderBoardPos[];

// Draw the four faces of the race order on the board.
void rockinRaceway_OrderBoardUpdate(s16 *models, void *sprite, s32 order) {
    s32 *digits = (s32 *)order;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (digits[i] < 0) {
            rockinRaceway_SprModelFrameSet(models[i], sprite, 8, &rockinRaceway_OrderSprColor);
        } else {
            if (digits[i] >= 4) {
                digits[i] = 0;
            }
            rockinRaceway_SprModelFrameSet(models[i], sprite, GwPlayer[digits[i]].chr, &rockinRaceway_OrderSprColor);
        }
        Hu3DModelPosSet(models[i], rockinRaceway_OrderBoardPos[i].x, rockinRaceway_OrderBoardPos[i].y + 400.0 * 0.1f, rockinRaceway_OrderBoardPos[i].z);
        Hu3DModelRotSet(models[i], 95.72f, 0.0f, 0.0f);
    }
}

extern RGBA rockinRaceway_TimeSprColor;
extern Vec rockinRaceway_TimeBoardPos[];

// Draw the time and record digits on the board.
void rockinRaceway_TimeBoardUpdate(s16 *models, void *sprite, s32 times) {
    s32 *digits = (s32 *)rockinRaceway_TimeDigits;
    s32 i;

    for (i = 0; i < 12; i++) {
        if (digits[i] >= 9) {
            digits[i] = 9;
        } else if (digits[i] < 0) {
            digits[i] = 0;
        }
        rockinRaceway_SprModelFrameSet(models[i], sprite, digits[i], &rockinRaceway_TimeSprColor);
        Hu3DModelPosSet(models[i], rockinRaceway_TimeBoardPos[i].x, rockinRaceway_TimeBoardPos[i].y + 400.0 * 0.1f, rockinRaceway_TimeBoardPos[i].z);
        Hu3DModelRotSet(models[i], 95.72f, 0.0f, 0.0f);
    }
}
