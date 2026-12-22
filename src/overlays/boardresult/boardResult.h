#ifndef BOARDRESULT_H
#define BOARDRESULT_H

// Board results ceremony (overlay boardresult), shown after the last turn of a board.
//
// Opening: the Millennium Star gathers the four players and brings them above the clouds,
// where the guide hosts. Each player's stars and then coins are shown. If board flag 0xF
// is set (read here as "bonus stars on"), three bonus stars are given: Minigame, Coin and
// Happening. A bonus star goes to everyone tied for the most, and to nobody if all four
// tie. Places are by stars, then coins; players still tied roll dice. The places are then
// revealed from last to second, and the winner rises with fireworks.
//
// kakusiMasuItemHis (a main segment array) holds the final order here: index is the place,
// value is the player.
//
// The fireworks are model particle effects. One flies from a start point to a target and
// bursts into the shape of the white pixels of a picture.
//
// Unnamed shared functions used (meanings inferred from use):
//   func_8001xxxx_main    model and particle effect handling (8001C258 flag 4 hides)
//   func_8005xxxx_main    sprites
//   MBDPlayerPosMoveCreate starts a process that moves a position over a number of frames
//   MBDModelCreate creates a board object (0x3B Millennium Star, 0x3E guide,
//                         0x1D star, 0x1A coin)

typedef struct BoardResultCharHeights {
    f32 v[8];
} BoardResultCharHeights;

typedef struct BoardResultFileList {
    s32 v[8];
} BoardResultFileList;

typedef struct BoardResultMessageList {
    s32 v[3];
} BoardResultMessageList;

typedef struct BoardResultCharMotionSet {
    /* 0x00 */ s16 winMotion;
    /* 0x02 */ s16 winnerMotion;
    /* 0x04 */ char unk04[0xC];
} BoardResultCharMotionSet;

typedef struct MotionLinkWork {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ char unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ char unk_0B;
} MotionLinkWork; // sizeof 0xC

typedef struct BoardResultCountSprite {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 group;
} BoardResultCountSprite;

typedef struct BoardResultSpriteFiles {
    s32 v[4];
} BoardResultSpriteFiles;

typedef struct BoardResultSpritePos {
    f32 v[4][2];
} BoardResultSpritePos;

typedef struct BoardResultFacePart {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ f32 unk08;
    /* 0x0C */ char unk0C[0xC];
    /* 0x18 */ f32 unk18;
} BoardResultFacePart;

struct BoardResultSpark *boardResult_EmitSpark(s16, f32, f32, f32, f32, f32, f32, u8, u8, u8);

typedef struct BoardResultSpiralSetup {
    char unk_00[0x18];
    s32 unk_18;
    f32 unk_1C;
    s32 unk_20;
    char unk_24[0xC];
    Vec unk_30;
    char unk_3C[0x10];
} BoardResultSpiralSetup;

typedef struct BoardResultFireworkSetup {
    /* 0x00 */ u32 pictureFile;
    /* 0x04 */ s16 flags;
    /* 0x06 */ s16 burstTime;
    /* 0x08 */ s16 flightTime;
    /* 0x0A */ s16 nextFlightTime;
    /* 0x0C */ Vec target;
    /* 0x18 */ Vec start;
    /* 0x24 */ Vec curTarget;
    /* 0x30 */ Vec curStart;
    /* 0x3C */ f32 wobbleX;
    /* 0x40 */ f32 wobbleY;
    /* 0x44 */ f32 wobbleZ;
    /* 0x48 */ f32 wobblePhase;
} BoardResultFireworkSetup; // sizeof 0x4C

// Work area allocated by func_8010BD30 (HuMemAllocTag 0x4C bytes) and stored at
// the process object's user_data (offset 0x8C). Total size is 0x4C; fields are
// added as functions are decompiled.
typedef struct BoardResultFirework {
    /* 0x00 */ s32 pictureFile;
    /* 0x04 */ s16 flags;
    /* 0x06 */ s16 burstTime;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 nextFlightTime;
    /* 0x0C */ Vec target;
    /* 0x18 */ Vec start;
    /* 0x24 */ char unk_24[0x28];
} BoardResultFirework; // sizeof 0x4C

typedef struct BoardResultSpark {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 size;
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 z;
    /* 0x18 */ f32 delay;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 velX;
    /* 0x28 */ f32 velY;
    /* 0x2C */ f32 velZ;
} BoardResultSpark; // sizeof 0x30

typedef struct BoardResultEmitter {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 time;
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ f32 duration;
    /* 0x0C */ char unk0C[0xC];
    /* 0x18 */ void (*update)(s16);
    /* 0x1C */ char unk1C[0x3C];
    /* 0x58 */ BoardResultSpark *particles;
} BoardResultEmitter;

typedef struct BoardResultImage {
    /* 0x00 */ u16 *data;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
} BoardResultImage;

typedef struct BoardResultTrailParticle {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ f32 life;
    /* 0x0C */ Vec pos;
    /* 0x18 */ char unk18[0xC];
    /* 0x24 */ Vec vel;
} BoardResultTrailParticle; // sizeof 0x30

typedef struct BoardResultTrailEmitter {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 time;
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[0x52];
    /* 0x58 */ BoardResultTrailParticle *sparks;
} BoardResultTrailEmitter;

typedef struct BoardResultSpiralWork {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ Vec unk_0C;
    /* 0x18 */ Vec start;
    /* 0x24 */ Vec unk_24;
    /* 0x30 */ Vec curStart;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
} BoardResultSpiralWork; // sizeof 0x4C

typedef struct BoardResultSpiralFullParticle {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
    /* 0x04 */ f32 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
} BoardResultSpiralFullParticle; // sizeof 0x30

typedef struct BoardResultSpiralEmitter {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 time;
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ f32 duration;
    /* 0x0C */ char unk0C[0xC];
    /* 0x18 */ void (*update)(s16);
    /* 0x1C */ char unk1C[0x3C];
    /* 0x58 */ BoardResultSpiralFullParticle *particles;
} BoardResultSpiralEmitter;

typedef struct BoardResultSpiralParticle {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ char unk03[5];
    /* 0x08 */ f32 life;
    /* 0x0C */ Vec pos;
    /* 0x18 */ char unk18[0xC];
    /* 0x24 */ Vec vel;
} BoardResultSpiralParticle; // sizeof 0x30

typedef struct BoardResultColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} BoardResultColor;

extern BoardResultCharHeights boardResult_CharHeights;
extern const BoardResultFileList boardResult_WinMotionFiles;
extern const BoardResultFileList boardResult_WinnerMotionFiles;
extern const BoardResultMessageList boardResult_TieMessages;
extern GW_PLAYER *boardResult_Players[4];
extern Object *boardResult_Clouds[6];
extern Object *boardResult_Platforms[4];
extern Object *boardResult_Guide;
extern s16 boardResult_GuideFaces[4];
extern BoardResultCharMotionSet boardResult_CharMotions[4];
extern s32 boardResult_CeremonyDoneF;
extern Vec boardResult_PrizeStartPos;
extern Vec boardResult_PrizeShowPos;
extern Vec boardResult_GuideStartPos;
extern Vec boardResult_GuideCenterPos;
extern Vec boardResult_GuideLeavePos;
extern Vec boardResult_PlatformPos[5];
extern Vec boardResult_CloudPos[3];
extern Vec boardResult_StarStartPos;
extern Vec boardResult_StarArrivePos;
extern Vec boardResult_StarRevealPos;
extern Vec boardResult_StarFinalPos;
extern Vec boardResult_PlayerPos[4];
extern Vec boardResult_RevealStartPos[4];
extern Vec boardResult_ShufflePos[16];
extern Vec boardResult_OutPos[4];
extern Vec boardResult_WinnerPos[8];
extern s32 boardResult_GuideMotionList;
extern s32 boardResult_StopCloudsF;
extern f32 boardResult_CloudSpeed;
extern u32 D_80101200_shared_board[];
extern s32 boardResult_OpeningMotionList[];
extern u32 boardResult_CeremonyMotionList[];
extern s32 boardResult_CeremonyMotionNos[];
extern s32 *boardResult_OpeningMotions[];
extern s32 *boardResult_CeremonyMotions[];
extern u8 boardResult_BoardNo;
extern MotionLinkWork *HmfAnimTbl;
extern s16 boardResult_GuideFaceLink;
extern s16 boardResult_GuideFaceAnim;
extern s32 boardResult_CloudGoneF[6];
extern Object *boardResult_MillenniumStar;
extern omObjData *boardResult_PulseObjs[];
extern BoardResultCountSprite boardResult_CountSprites[];
extern s16 boardResult_DigitAnimLow;
extern BoardResultSpriteFiles boardResult_TitleFiles;
extern BoardResultSpritePos boardResult_TitlePosA;
extern BoardResultSpritePos boardResult_TitlePosB;
extern Vec boardResult_StarOpeningPos;
extern Vec boardResult_OpeningCenterPos;
extern s32 boardResult_GatherMotionFiles[5];
extern s32 boardResult_DigitAnim;
extern Object *boardResult_BonusStars[4];
extern s16 boardResult_BonusSparkles[4];
extern Vec *boardResult_TiedPos[];
extern Vec boardResult_GuideAsidePos;
extern Vec boardResult_ReturnPos[4];
extern f32 boardResult_CloudSpeedOffsets[6];
extern s32 boardResult_FireworkPictures[];
extern BoardResultColor boardResult_SpiralColors[];

u8 HuSprAnimDataLoad(s32);
void boardResult_UpdateCloudScroll(omObjData *obj);
void boardResult_UpdatePlatformSway(omObjData *obj);
void boardResult_UpdatePlatformArc(omObjData *obj);
void boardResult_UpdateGuideArc(omObjData *obj);
void boardResult_DropPlayerIn(void);
void boardResult_ShowCoinCounts(void);
void boardResult_ShowStarCounts(void);
void boardResult_AwardBonusStars(s16 sparkle);
void boardResult_MoveClouds(void);
void boardResult_RunFireworks(void);
void boardResult_UpdateStarSway(omObjData *obj);
s16 boardResult_CreateGuideFaceAnim(s16 model, s32 dataNum, char *name);
void boardResult_SetGuideFace(s16 model, s16 motion);
s16 boardResult_LoadFaceMotion(s32 dirAndFile);
void boardResult_HideCoinCounts(void);
void boardResult_HideStarCounts(void);
s32 boardResult_AreCloudsGone(void);
Process *MBDPlayerPosMoveCreate(Vec *, Vec *, Vec *, s32);
void MBDPlayerModelCreate(s16 playerNo, u32 *arg1, s32 arg2);
void MBDDlgWinExecQuiet(s16 arg0, s32 arg1);
void MBDDlgWinInsertCreateQuiet(s16 arg0, s32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6);
Process *MBDModelMtxSpinCreate(Object *obj, f32 arg1, f32 arg2, s32 arg3);
u32 MBDFollowObjCreate(Object *arg0, s16 arg1, s16 arg2);
void MBDPlayerAcceptWaitMes(void);
void MBDVecForwardSet(Vec *out);
void MBDPlayerModelKill(s16 arg0);
void MBDDlgWinPromptWaitQuiet(void);
void MBDDiceNumberSprCreate(s32);
void MBDDiceBlockCreate(s32);
void MBDDiceBlockHit(s32);
void MBDDiceModeShowSet(void);
s32 MBDDiceRollValueGet(s32 arg0);
void MBDArrayShuffle(u8 *output, s32 count);
void HuParticleFlagSet(s16, s32, s32);
void HuMtxRotXF(f32 *, f32);
void boardResult_Main(void);
void boardResult_WatchEnd(omObjData *obj);
void boardResult_InitBoardSystems(void);
void boardResult_InitView(void);
s32 HuAnimDataRead(void *);
void HmfAnimHide(HmfData *);
void HmfAnimShow(HmfData *);
void HmfAnimFlagSet(s16, s32, s32);
void boardResult_PlayOpening(void);
void boardResult_RunCeremony(void);
void boardResult_Exit(void);
void HuSndSeFadeOutAll(s32);
f32 sindf(f32);
BoardResultFacePart *Hu3DModelObjGroupGet(s16, char *);
void Hu3DMotionTrackOff(s16, s32, char *, s32, s32);
s16 ModelReadTemp(s32);
void Hu3DMotionCopyAll(s16, s16);
void MBDVecDirGet(Vec *, Vec *, Vec *);
void Hu3DModelObjTexScrollSet(s16, f32, s32, s32, s32, char *, s32);
void MBDCamera3Dto2D(Vec *, Vec2f *);
void boardResult_UpdateCountPulse(omObjData *obj);
void MBDMotionShiftStart(Object *, s32, s32);
void boardResult_GiveBonusStar(u8 *flags);
s32 MBDRand(f32);
void boardResult_RandomizeFirework(void *firework, s32 slot);
void boardResult_CloseView(void);
void boardResult_CloseBoardSystems(void);
void SLSaveCommon(s32);
void GWPlayNumInc(s32);
void GWCharPlayNumInc(s32, u8);
void HuParticleSetup(s16, s32, s32, void (*)(s16));
s32 HuParticleFlagGet(s16);
void HuParticleCountSet(s16, s32);
void boardResult_SetBurstPicture(s16 model, u32 file);
void boardResult_UpdateBurst(s16 model);
void boardResult_UpdateTrail(s16 modelId);
void boardResult_SpiralSparksProcess(void);
void boardResult_FireworkProcess(void);
void boardResult_OverlayMain(void);
BoardResultSpark *boardResult_EmitSpark(s16 model, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz, u8 r, u8 g, u8 b);
void boardResult_CreateSpiralSparks(void);

#endif
