#ifndef DUELRESULT_H
#define DUELRESULT_H

// Duel board results (overlay duelresult).
//
// Sequence: an opening where the object called the host here takes in both players, then
// the comparison. Stars are compared first and coins break a tie. If both are equal the
// game is a draw. Otherwise the winner rises with fireworks and the loser drops away.
//
// The global kakusiMasuItemHis is reused to pass the result on: [0] winner, [1] loser,
// [2] 0 for a winner or -1 for a draw.
//
// "Host" is board object 0x3B, the Millennium Star: its model has eyebrow and moustache parts,
// which the opening moves. "Guide" is board object 0x3E, Tumble (the walking die), whom MBDGuideCreate also uses.
// "Rides" (model 0x1301C8) is a descriptive name; the code does not say what the model is.
//
// Fireworks: each is a process with a work area. It rises from start to target, then bursts
// into the white pixels of a picture. Flag 1 is set when a burst ends; flag 2 repeats it
// without waiting. Picture particles keep their destination in velX and velY, and velZ is 1
// for them; trail sparks use velX to velZ as a real velocity.
//
// Unnamed shared functions used (meanings inferred from use):
//   MBDPlayerPosMoveCreate  moves a point to a destination over a number of frames
//   MBDDlgWinExecQuiet  shows a message
//   func_8001Cxxx_main     model flags and motions (flag 4 hides a model)
//   func_8000CFxx_main     points a camera

typedef struct DuelResultHeights {
    f32 height[8];
} DuelResultHeights;

typedef struct DuelResultMotions {
    /* 0x00 */ s16 standMotion;
    /* 0x02 */ s16 winMotion;
    /* 0x04 */ char unk04[0xC];
} DuelResultMotions;

typedef struct DuelResultFiles8 {
    s32 file[8];
} DuelResultFiles8;

typedef struct MotionLinkWork {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ char unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ char unk_0B;
} MotionLinkWork; // sizeof 0xC

typedef struct DuelResultSprSlot {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 group;
} DuelResultSprSlot;

typedef struct DuelResultFiles4 {
    s32 file[4];
} DuelResultFiles4;

typedef struct DuelResultPos4 {
    f32 pos[4][2];
} DuelResultPos4;

typedef struct DuelResultPart {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ f32 unk08;
    /* 0x0C */ char unk0C[0xC];
    /* 0x18 */ f32 unk18;
} DuelResultPart;

struct DuelResultParticle *duelResult_SpawnSpark(s16, f32, f32, f32, f32, f32, f32, u8, u8, u8);

// Work area allocated by duelResult_CreateFirework and stored at the process's user_data
// (see Process.user_data). Total size is 0x4C.
typedef struct DuelResultWork {
    /* 0x00 */ u32 pictureFile;
    /* 0x04 */ s16 flags;
    /* 0x06 */ s16 burstTime;
    /* 0x08 */ s16 riseFrames;
    /* 0x0A */ s16 riseTime;
    /* 0x0C */ Vec target;
    /* 0x18 */ Vec start;
    /* 0x24 */ Vec curTarget;
    /* 0x30 */ Vec curStart;
    /* 0x3C */ f32 swayX;
    /* 0x40 */ f32 swayY;
    /* 0x44 */ f32 swayZ;
    /* 0x48 */ f32 swayPhase;
} DuelResultWork; // sizeof 0x4C

typedef struct DuelResultSpiralInit {
    char unk_00[0x18];
    s32 startX;
    f32 startY;
    s32 startZ;
    char unk_24[0x28];
} DuelResultSpiralInit;

typedef struct DuelResultParticle {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
    /* 0x04 */ f32 fallSpeed;
    /* 0x08 */ f32 size;
    /* 0x0C */ f32 posX;
    /* 0x10 */ f32 posY;
    /* 0x14 */ f32 posZ;
    /* 0x18 */ f32 hangTime;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 velX;
    /* 0x28 */ f32 velY;
    /* 0x2C */ f32 velZ;
} DuelResultParticle; // sizeof 0x30

typedef struct DuelResultBC {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 time;
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ f32 burstTime;
    /* 0x0C */ char unk0C[0xC];
    /* 0x18 */ void (*update)(s16);
    /* 0x1C */ char unk1C[0x3C];
    /* 0x58 */ DuelResultParticle *particles;
} DuelResultBC;

typedef struct DuelResultTex {
    /* 0x00 */ u16 *data;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
} DuelResultTex;

typedef struct DuelResultSpark {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ f32 size;
    /* 0x0C */ Vec pos;
    /* 0x18 */ char unk18[0xC];
    /* 0x24 */ Vec vel;
} DuelResultSpark; // sizeof 0x30

typedef struct DuelResultSparkState {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 time;
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[0x52];
    /* 0x58 */ DuelResultSpark *particles;
} DuelResultSparkState;

typedef struct DuelResultSpiralWork {
    /* 0x00 */ u32 pictureFile;
    /* 0x04 */ s16 flags;
    /* 0x06 */ s16 burstTime;
    /* 0x08 */ s16 riseFrames;
    /* 0x0A */ s16 riseTime;
    /* 0x0C */ Vec target;
    /* 0x18 */ Vec start;
    /* 0x24 */ Vec curTarget;
    /* 0x30 */ Vec curStart;
    /* 0x3C */ f32 swayX;
    /* 0x40 */ f32 swayY;
    /* 0x44 */ f32 swayZ;
    /* 0x48 */ f32 swayPhase;
} DuelResultSpiralWork; // sizeof 0x4C

typedef struct DuelResultSpiralParticle {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
    /* 0x04 */ f32 fallSpeed;
    /* 0x08 */ f32 size;
    /* 0x0C */ f32 posX;
    /* 0x10 */ f32 posY;
    /* 0x14 */ f32 posZ;
    /* 0x18 */ f32 hangTime;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 velX;
    /* 0x28 */ f32 velY;
    /* 0x2C */ f32 velZ;
} DuelResultSpiralParticle; // sizeof 0x30

typedef struct DuelResultSpiralBC {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 time;
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ f32 burstTime;
    /* 0x0C */ char unk0C[0xC];
    /* 0x18 */ void (*update)(s16);
    /* 0x1C */ char unk1C[0x3C];
    /* 0x58 */ DuelResultSpiralParticle *particles;
} DuelResultSpiralBC;

typedef struct DuelResultSpiralSpark {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ char unk03[5];
    /* 0x08 */ f32 size;
    /* 0x0C */ Vec pos;
    /* 0x18 */ char unk18[0xC];
    /* 0x24 */ Vec vel;
} DuelResultSpiralSpark; // sizeof 0x30

typedef struct DuelResultColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} DuelResultColor;

extern DuelResultHeights duelResult_CharHeights;
extern const DuelResultFiles8 duelResult_StandMotionFiles;
extern const DuelResultFiles8 duelResult_WinMotionFiles;
extern const DuelResultFiles8 duelResult_CharObjectIds;
extern GW_PLAYER *duelResult_Players[2];
extern Object *duelResult_Clouds[6];
extern Object *duelResult_Rides[2];
extern Object *duelResult_WinnerRides[2];
extern Object *duelResult_WinnerCopies[2];
extern Object *duelResult_Guide;
extern s16 duelResult_GuideFaces[5];
extern DuelResultMotions duelResult_PlayerMotions[2];
extern s32 duelResult_CleanupDoneF;
extern Vec duelResult_IconStartPos;
extern Vec duelResult_IconShowPos;
extern Vec duelResult_GuideStartPos;
extern Vec duelResult_GuideCenterPos;
extern Vec duelResult_GuideSidePos;
extern Vec duelResult_RidePos[3];
extern Vec duelResult_SkyLayerPos[3];
extern Vec duelResult_HostStartPos;
extern Vec duelResult_HostShowPos;
extern Vec duelResult_HostLowPos;
extern Vec duelResult_HostExitPos;
extern Vec duelResult_HostHighPos;
extern Vec duelResult_PathPoints[];
extern s32 duelResult_GuideCreateArg;
extern s32 duelResult_CloudsLeavingF;
extern f32 duelResult_CloudSpeed;
extern u32 D_80101200_shared_board[];
extern s32 duelResult_OpeningMotionFiles[];
extern u32 duelResult_ResultMotionFiles[];
extern s32 *duelResult_OpeningMotionTables[];
extern s32 *duelResult_ResultMotionTables[];
extern u8 duelResult_BoardIndex;
extern s16 duelResult_FaceAnimSlot;
extern MotionLinkWork *HmfAnimTbl;
extern s16 duelResult_FaceAnimId;
extern s32 duelResult_CloudGoneF[6];
extern u16 D_800D530C_main;
extern Object *duelResult_Host;
extern omObjData *duelResult_PulseObjs[];
extern DuelResultSprSlot duelResult_CoinCountGroups[];
extern s16 duelResult_DigitSpriteId;
extern DuelResultFiles4 duelResult_PanelFiles;
extern DuelResultPos4 duelResult_PanelPosLeft;
extern DuelResultPos4 duelResult_PanelPosRight;
extern Vec duelResult_HostOpeningPos;
extern Vec duelResult_OpeningPlayerPos;
extern s32 duelResult_HostMotionFiles[5];
extern s32 duelResult_DigitSpriteFile;
extern Object *duelResult_StarCountModels[2];
extern void *duelResult_StarCountTextures[2];
extern s32 duelResult_StarCountAnims[2];
extern f32 duelResult_CloudSpeedOffsets[6];
extern s32 duelResult_FireworkPictures[];
extern DuelResultColor duelResult_SpiralColors[];

u8 HuSprAnimDataLoad(s32);
void duelResult_UpdateSkyScroll(omObjData *obj);
void duelResult_UpdateRideSpin(omObjData *obj);
void duelResult_UpdateRideSwoop(omObjData *obj);
void duelResult_UpdateGuideSwoop(omObjData *obj);
void duelResult_PlayerRideProc(void);
void duelResult_ShowCoinCounts(void);
void duelResult_ShowStarCounts(void);
void duelResult_HideStarCounts(void);
void duelResult_CloudProc(void);
void duelResult_FireworkShowProc(void);
s16 duelResult_CreateFaceAnim(s16 model, s32 dataNum, char *name);
void duelResult_SetFaceAnim(s16 model, s16 motion);
s16 duelResult_LoadFaceAnim(s32 dirAndFile);
void duelResult_HideCoinCounts(void);
s32 duelResult_AreCloudsGone(void);
void duelResult_UpdateHostBob(omObjData *obj);
Process *MBDPlayerPosMoveCreate(Vec *, Vec *, Vec *, s32);
void MBDPlayerModelCreate(s16 playerNo, u32 *arg1, s32 arg2);
void MBDDlgWinExecQuiet(s16 arg0, s32 arg1);
void MBDDlgWinInsertCreateQuiet(s16 arg0, s32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6);
Process *MBDModelMtxSpinCreate(Object *obj, f32 arg1, f32 arg2, s32 arg3);
u32 MBDFollowObjCreate(Object *arg0, s16 arg1, s16 arg2);
void MBDPlayerAcceptWait(void);
void MBDVecForwardSet(Vec *out);
void MBDPlayerModelKill(s16 arg0);
void HuParticleFlagSet(s16, s32, s32);
void HuMtxRotXF(f32 *, f32);
void duelResult_MainProc(void);
void duelResult_UpdateWatchEnd(omObjData *obj);
void duelResult_InitBoardSystems(void);
void duelResult_InitScene(void);
s32 HuAnimDataRead(void *);
void HmfAnimHide(HmfData *);
void HmfAnimShow(HmfData *);
void HmfAnimFlagSet(s16, s32, s32);
void duelResult_UpdateExit(void);
void HuSndSeFadeOutAll(s32);
void duelResult_PlayOpening(void);
void duelResult_PlayResults(void);
f32 sindf(f32);
DuelResultPart *Hu3DModelObjGroupGet(s16, char *);
void Hu3DMotionTrackOff(s16, s32, char *, s32, s32);
s16 ModelReadTemp(s32);
void Hu3DMotionCopyAll(s16, s16);
void MBDVecDirGet(Vec *, Vec *, Vec *);
void Hu3DModelObjTexScrollSet(s16, f32, s32, s32, s32, char *, s32);
void MBDCamera3Dto2D(Vec *, Vec2f *);
void duelResult_PulseCoinCount(omObjData *obj);
void HmfAnimKill2(s16);
s32 MBDRand(f32);
void duelResult_PlaceFirework(void *firework, s32 slot);
void duelResult_CloseBoardSystems(void);
void duelResult_CloseScene(void);
void GWPlayNumInc(s32);
void GWCharPlayNumInc(s32, u8);
void SLSaveCommon(s32);
void SLSaveDuel(s32);
void HuParticleSetup(s16, s32, s32, void (*)(s16));
s32 HuParticleFlagGet(s16);
void HuParticleCountSet(s16, s32);
void duelResult_BuildPictureBurst(s16 model, u32 file);
void duelResult_UpdateBurst(s16 model);
void duelResult_UpdateSparks(s16 modelId);
void duelResult_SpiralFireworkProc(void);
void duelResult_FireworkProc(void);
void duelResult_OverlayMain(void);
void duelResult_PulseStarCount(omObjData *obj);
DuelResultParticle *duelResult_SpawnSpark(s16 model, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz, u8 r, u8 g, u8 b);
void duelResult_CreateSpiralFirework(void);

#endif
