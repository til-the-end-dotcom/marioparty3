#include "common.h"
#include "logJam.h"

extern s16 Hu3DMallocTag;
extern u8 Hu3DBufNum;
extern Gfx logJam_SprGfxSetup[];
s32 logJam_SprModelGfxBuild(HuSprite_Unk84_Struct *image, HmfData *hmf, f32 scale, u16 offsetX, u16 offsetY);

extern LogJamTally *logJam_Tally;

extern u8 Hu3DBufNo;

void MgModelMotionRewind(u8);

f32 logJam_AngleApproach(f32 goal, f32 value, f32 maxStep);

extern LogJamSlot *logJam_Slot;

typedef union LogJamColor {
    struct {
        u32 r : 8;
        u32 g : 8;
        u32 b : 8;
        u32 a : 8;
    } c;
    u32 rgba;
} LogJamColor;

void logJam_BgInit(omObjData *);
extern u16 MgFloorObjNum;
extern omObjData *MgFloorObjs[];

extern s16 *logJam_LogModel;

u32 logJam_PtrGet(omObjData *);
void logJam_MotionShiftCheck(omObjData *);

extern LogJamLog *logJam_Log;

void logJam_MotionShift(omObjData *obj, s16 motion, s32 blend);

extern s32 logJam_LogModelFile[];

extern omObjData *logJam_LogObj;
void logJam_LogKill(s16);

extern void *HuMemAllocTag(s32 size, s16 tag);

extern HmfModel *HmfModelData;

extern LogJamSprites *logJam_SprData;

extern u16 MgPlayerNum;
extern s16 MgItemNum;
extern s32 logJam_FrameNo;
extern s32 logJam_StateTime;
extern s32 logJam_TimeLeft;
extern s32 logJam_State;
extern s32 logJam_ResultTime;
extern s16 logJam_Unused;
extern omObjData *logJam_MainObj;
extern LogJamMgInfo logJam_FlowData;
void logJam_Start(omObjData *obj);
void MgFlowInit(LogJamMgInfo *);
s16 omCameraViewAdd(void);

// Set up the screen, camera, lights and the main object.
void logJam_Init(void) {
    u8 cam;

    Hu3DAnimInit(0x32);
    omInitObjMan(0x32, 0);
    omSysObjInit();
    HmfSprInit(0x10);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    HmfLightColorSet(0, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, -56.0f, 50.0f, 56.0f);
    omCameraInit(1);
    cam = omCameraViewAdd();
    ScissorSet(cam, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cam, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 4000.0f);
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgItemNum = 0;
    logJam_TimeLeft = 900;
    logJam_StateTime = 0;
    logJam_FrameNo = 0;
    logJam_State = -1;
    logJam_ResultTime = 0;
    logJam_Unused = -1;
    logJam_SprData = HuMemAllocTag(0x40, 0x7918);
    logJam_MainObj = omAddObj(0x20, 0, 0, -1, logJam_Start);
    memset(&logJam_FlowData, 0, sizeof(logJam_FlowData));
    // MgFlowData byte 1: type of the start and finish messages
    logJam_FlowData.unk01 = 4;
    MgFlowInit(&logJam_FlowData);
}

void logJam_Main(omObjData *);
void logJam_PlayersCreate(void);
void logJam_LogInit(void);
void logJam_TallyCreate(void);
void logJam_PuffInit(void);
void logJam_MissFxInit(void);
void logJam_CameraInit(void);
extern s32 logJam_Flag10Set;

// First frame: create everything, then hand over to logJam_Main.
void logJam_Start(omObjData *obj) {
    obj->func = logJam_Main;
    logJam_BgCreate();
    logJam_TallyCreate();
    logJam_PuffInit();
    logJam_MissFxInit();
    logJam_LogModelLoad();
    logJam_PlayersCreate();
    logJam_LogInit();
    logJam_CameraInit();
    if (_CheckFlag(0xA) != 0) {
        logJam_Flag10Set = 1;
    }
}

typedef struct LogJamTeamMember {
    /* 0x00 */ char unk00[6];
    /* 0x06 */ s16 result;
    /* 0x08 */ char unk08[0x10];
    /* 0x18 */ s16 player;
    /* 0x1A */ char unk1A[2];
    /* 0x1C */ s16 chr;
} LogJamTeamMember;

typedef struct LogJamTeam {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ LogJamTeamMember *tosser;
    /* 0x0C */ LogJamTeamMember *chopper;
    /* 0x10 */ char unk10[2];
    /* 0x12 */ s16 score;
} LogJamTeam;

extern omObjData *logJam_TeamObj[];
void MgFlowStateSet(s32);
s16 logJam_PlayersAllState(s16 value);
void logJam_LogClose(void);
void logJam_PlayersModelKill(void);
void logJam_LogModelKill(void);
void logJam_Exit(void);
void logJam_QuitCheck(omObjData *obj);

// Run the states: messages, the 30 second timer and the result.
void logJam_Main(omObjData *obj) {
    LogJamTeam *team1;
    LogJamTeam *team2;

    switch (logJam_State) {
        case -1:
            if (logJam_StateTime >= 2) {
                WipeCreateIn(0xFF, 0x10);
                logJam_State = 0;
                logJam_StateTime = 0;
            }
            break;
        case 0:
            if (WipeStatGet() == 0) {
                GMesCreate(5);
                HuAudFXPlay(0xE);
                logJam_State++;
                logJam_StateTime = 0;
            }
            break;
        case 1:
            if (logJam_StateTime == 30) {
                HuAudSeqPlay(0x2E);
            }
            if (GMesStatGet() == 0) {
                GMesCreate(0x1A, (logJam_TimeLeft + 29) / 30, 0x9C, 0x20);
                MgFlowStateSet(2);
                logJam_State++;
            }
            break;
        case 2:
            GMesTimerValueSet((logJam_TimeLeft-- + 28) / 30);
            if (logJam_TimeLeft <= 0) {
                GMesTimerEnd();
                GMesCreate(0x10);
                MgFlowStateSet(3);
                HuAudSeqFadeOut(0x78);
                logJam_TimeLeft = 0;
                logJam_StateTime = 0;
                logJam_State++;
            }
            break;
        case 3:
            if (logJam_PlayersAllState(0xE) && GMesStatGet() == 0) {
                MgFlowStateSet(4);
                logJam_LogClose();
                logJam_PlayersModelKill();
                logJam_LogModelKill();
                logJam_StateTime = 0;
                logJam_State++;
            }
            break;
        case 4:
            if (logJam_PlayersAllState(0x11)) {
                team1 = (LogJamTeam *)logJam_PtrGet(logJam_TeamObj[0]);
                team2 = (LogJamTeam *)logJam_PtrGet(logJam_TeamObj[1]);
                if (team1->score > team2->score) {
                    GMesCreate(0x1E, team1->tosser->chr, team1->chopper->chr);
                    GwPlayer[team1->tosser->player].bonusCoin += 10;
                    GwPlayer[team1->chopper->player].bonusCoin += 10;
                    team1->tosser->result = team1->chopper->result = 0;
                    team2->tosser->result = team2->chopper->result = 1;
                    HuAudSeqPlay(0x66);
                    logJam_ResultTime = 0x8C;
                } else if (team1->score < team2->score) {
                    GMesCreate(0x1E, team2->tosser->chr, team2->chopper->chr);
                    GwPlayer[team2->tosser->player].bonusCoin += 10;
                    GwPlayer[team2->chopper->player].bonusCoin += 10;
                    team1->tosser->result = team1->chopper->result = 1;
                    team2->tosser->result = team2->chopper->result = 0;
                    HuAudSeqPlay(0x66);
                    logJam_ResultTime = 0x8C;
                } else {
                    GMesCreate(0x20);
                    team1->tosser->result = team1->chopper->result = 1;
                    team2->tosser->result = team2->chopper->result = 1;
                    HuAudSeqPlay(0x6C);
                    logJam_ResultTime = 0x90;
                }
                logJam_StateTime = 0;
                logJam_State++;
            }
            break;
        case 5:
            if (GMesStatGet() == 0) {
                logJam_StateTime = 0;
                logJam_State++;
            }
            break;
        case 6:
            if (logJam_StateTime >= 16) {
                WipeCreateOut(0, 0x10);
                HuAudSeqFadeOut(0x10);
                HuAudFXFadeOutAll(0x10);
                logJam_StateTime = 0;
                logJam_State++;
            }
            break;
        default:
            if (WipeStatGet() == 0) {
                obj->func = (omObjFunc)logJam_Exit;
            }
            break;
    }
    logJam_QuitCheck(obj);
    logJam_FrameNo++;
    logJam_StateTime++;
}

// Leave the minigame.
void logJam_Exit(void) {
    HuAudSeqStop();
    omOvlReturnEx(1);
}

extern s32 logJam_QuitTimer;
extern s16 logJam_QuitFadeTime[];

// Fade out and leave early when asked to.
void logJam_QuitCheck(omObjData *obj) {
    if (logJam_QuitTimer != 0) {
        if (logJam_QuitTimer == 1) {
            obj->func = (omObjFunc)logJam_Exit;
        }
        logJam_QuitTimer--;
    } else if (omSysExitReq == 1 && WipeStatGet() == 0) {
        logJam_QuitTimer = 16;
        WipeCreateOut(0, logJam_QuitFadeTime[0]);
        HuAudSeqFadeOut(logJam_QuitFadeTime[0]);
        HuAudFXFadeOutAll(logJam_QuitFadeTime[0]);
    }
}

extern LogJamTeamWork *logJam_TeamWork;
extern s32 logJam_PlayerOrder[];
extern s16 logJam_DefaultTeams[][2][2];
extern s16 logJam_SlotRole[];
extern s16 logJam_SlotPriority[];
extern Vec logJam_PlayerPos[];
extern f32 logJam_PlayerRotY[];
extern omObjData *MgPlayerObjs[];
void MgShadowTypeSet(s32);
void MgPhysicsInit(void);
void logJam_TeamUpdate(omObjData *obj);
void logJam_PlayerInit(omObjData *obj);
void logJam_PtrSet(omObjData *obj, u32 value);

// Make the two teams from the players' groups and create the four players.
void logJam_PlayersCreate(void) {
    s32 team[2][2];
    LogJamTeamWork *work;
    LogJamSlot *slot;
    omObjData *obj;
    s32 i;
    s32 j;
    s32 r;
    s32 bad;
    s32 count0;
    s32 count1;
    s32 count2;
    s32 count3;

    logJam_TeamWork = HuMemAllocTag(0x90, 0x7918);
    work = logJam_TeamWork;
    memset(work, 0, 0x90);
    logJam_Slot = HuMemAllocTag(0xE0, 0x7918);
    memset(logJam_Slot, 0, 0xE0);
    bad = 0;
    count3 = 0;
    count2 = 0;
    count1 = 0;
    count0 = 0;
    for (i = 0; i < 4; i++) {
        switch (r = GwPlayer[logJam_PlayerOrder[i]].group) {
            case 0:
                if (count0 > 0) {
                    bad = 1;
                } else {
                    team[0][1] = logJam_PlayerOrder[i];
                    count0++;
                }
                break;
            case 1:
                if (count1 > 0) {
                    bad = 1;
                } else {
                    team[0][0] = logJam_PlayerOrder[i];
                    count1++;
                }
                break;
            case 2:
                if (count2 > 0) {
                    bad = 1;
                } else {
                    team[1][0] = logJam_PlayerOrder[i];
                    count2++;
                }
                break;
            case 3:
                if (count3 > 0) {
                    bad = 1;
                } else {
                    team[1][1] = logJam_PlayerOrder[i];
                    count3++;
                }
                break;
            default:
                bad = 1;
                break;
        }
        if (bad) {
            break;
        }
    }
    if (bad) {
        r = rand8();
        r = r & 3;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                team[i][j] = logJam_DefaultTeams[r][i][j];
            }
        }
    }
    MgShadowTypeSet(1);
    MgPhysicsInit();
    for (i = 0; i < 2; i++, work++) {
        work->side = i;
        work->score = 0;
        work->unused14 = 0;
        work->log = -1;
        work->logKind = -1;
        work->frame = 0;
        work->flyingModel = -1;
        work->unused1E = 0;
        work->timer = 0;
        work->pos.x = (work->pos.y = (work->pos.z = 0.0f));
        work->rotX = (work->rotY = (work->rotZ = 0.0f));
        work->velY = 0.0f;
        work->rotXVel = (work->rotYVel = 0.0f);
        logJam_TeamObj[i] = omAddObj(i + 16, 0, 0, -1, logJam_TeamUpdate);
        logJam_PtrSet(logJam_TeamObj[i], (u32) work);
        for (j = 0; j < 2; j++) {
            slot = &logJam_Slot[(i * 2) + j];
            slot->index = (i * 2) + j;
            slot->side = i;
            slot->role = logJam_SlotRole[slot->index];
            slot->player = team[i][j];
            MgPlayerObjs[MgPlayerNum] = omAddObj(logJam_SlotPriority[slot->index], 8, 11, -1, logJam_PlayerInit);
            obj = MgPlayerObjs[MgPlayerNum];
            MgPlayerNum++;
            obj->trans.x = logJam_PlayerPos[slot->index].x;
            obj->trans.z = logJam_PlayerPos[slot->index].z;
            obj->rot.y = logJam_PlayerRotY[slot->index];
            logJam_PtrSet(obj, (u32) slot);
            if (slot->role == 0) {
                (*work).tosser = obj;
                work->tosserSlot = slot;
            } else {
                work->chopper = obj;
                work->chopperSlot = slot;
            }
        }
    }
}

const Vec logJam_PuffScale = { 0.7f, 0.7f, 0.7f };

extern Vec logJam_StumpPos[];
extern const Vec logJam_PuffScale;
u8 MgFlowStateGet(void);
extern LogJamColor logJam_DustColor;
void logJam_TosserUpdate(omObjData *, LogJamTeamWork *);
void logJam_ChopperUpdate(omObjData *, LogJamTeamWork *);
LogJamLog *logJam_LogGet(s16 index);
s32 logJam_PuffStart(Vec *pos, Vec *vel, Vec *scale, f32 speed, RGBA *color);
void logJam_TallySet(s16 team, s16 score);
f32 logJam_Approach(f32 goal, f32 value, f32 step);
void HuMtxIdentF(Mtx *);
void Hu3DMtxRotApply(Mtx *, f32, f32, f32);

// Per-frame update of one team: both players, the tally and a dropped log.
void logJam_TeamUpdate(omObjData *obj) {
    Vec pos;
    Vec scale = logJam_PuffScale;
    LogJamTeamWork *work;
    LogJamLog *log;
    s16 done = FALSE;

    work = (LogJamTeamWork *)logJam_PtrGet(obj);
    logJam_TosserUpdate(work->tosser, work);
    logJam_ChopperUpdate(work->chopper, work);
    if (work->score >= 30) {
        work->score = 29;
    }
    logJam_TallySet(work->side, work->score);
    if (MgFlowStateGet() == 3 && work->log != -1) {
        log = logJam_LogGet(work->log);
        pos.x = log->pos.x;
        pos.z = log->pos.z;
        pos.y = log->pos.y + 40.0000005960464478;
        logJam_PuffStart(&pos, NULL, &scale, 1.0f, (RGBA *)&logJam_DustColor);
        logJam_LogKill(work->log);
        work->log = work->logKind = -1;
    }
    if (work->flyingModel != -1) {
        work->rotX += work->rotXVel;
        work->rotY += work->rotYVel;
        work->pos.y += work->velY;
        work->velY -= 1.63330007f;
        work->pos.x = logJam_Approach(logJam_StumpPos[(s16)(work->side ^ 1)].x, work->pos.x, 7.0f);
        work->pos.z = logJam_Approach(logJam_StumpPos[(s16)(work->side ^ 1)].z, work->pos.z, 7.0f);
        if (work->pos.y < 184.000003337860107 && work->velY <= 0.0f) {
            done = TRUE;
            work->rotX = -225.0f;
            work->pos.y = 184.0f;
        }
        Hu3DModelPosSet(work->flyingModel, work->pos.x, work->pos.y, work->pos.z);
        Hu3DModelRotSet(work->flyingModel, 0.0f, work->rotY, 0.0f);
        if (work->timer >= 0) {
            pos.x = work->pos.x;
            pos.z = work->pos.z;
            pos.y = work->pos.y - 50.0;
            logJam_PuffStart(&pos, NULL, &scale, 1.0f, (RGBA *)&logJam_DustColor);
            Hu3DModelAttrChange(work->flyingModel, 4, 4);
            done = TRUE;
        }
        HuMtxIdentF((Mtx *)HmfModelData[work->flyingModel].mtx);
        Hu3DMtxTransApply((Mtx *)HmfModelData[work->flyingModel].mtx, 0.0f, -50.0f, 0.0f);
        Hu3DMtxRotApply((Mtx *)HmfModelData[work->flyingModel].mtx, work->rotX, 0.0f, 0.0f);
        work->timer++;
        if (done) {
            work->flyingModel = -1;
        }
    }
    work->frame++;
}

const char logJam_HookName[] = "item_hook";

typedef struct LogJamPlayerSetup {
    /* 0x00 */ s16 slot;
    /* 0x02 */ s16 role;   // 0 tosser, 1 chopper
    /* 0x04 */ s16 team;
    /* 0x06 */ s16 result;
    /* 0x08 */ s16 state;
    /* 0x0A */ s16 step;
    /* 0x0C */ s16 timer;
    /* 0x0E */ s16 duration;
    /* 0x10 */ s32 velY;
    /* 0x14 */ s32 winVoice;
    /* 0x18 */ s16 player;
    /* 0x1A */ s16 pad;
    /* 0x1C */ s16 chr;
    /* 0x1E */ s16 isCpu;
    /* 0x20 */ s16 level;
    /* 0x22 */ s16 log;
    /* 0x24 */ s16 button;
    /* 0x26 */ s16 pressed;
    /* 0x28 */ s16 comTimer;
    /* 0x2A */ s16 comInterval;
    /* 0x2C */ s16 comButtons;
    /* 0x2E */ s16 comWrongs;
    /* 0x30 */ s16 comMaxWrongs;
    /* 0x32 */ s16 motion;
    /* 0x34 */ s16 unused34;
} LogJamPlayerSetup;

typedef struct LogJamMgObjData {
    /* 0x00 */ char unk00[0x50];
    /* 0x50 */ u16 flags;
    /* 0x52 */ char unk52[0x9A];
    /* 0xEC */ s32 unkEC;
} LogJamMgObjData;

extern s32 CharModelFileTbl[][6];
extern s32 logJam_CharDir[];
extern s32 logJam_MotionFile[];
extern const char logJam_HookName[];
void MgPlayerCreate(omObjData *, u32, s32, u16, s32, s32);
void MgPlayerMotionRegisterData(omObjData *, u16, s32, s32, u16);
void Hu3DModelHookSet(s16, s16, char *);
s16 logJam_LogModelLink(s16 kind, s16 part);
void logJam_MotionSet(omObjData *obj, s16 index, s16 frame);
void logJam_PlayerUpdate(omObjData *obj);

// Load a player's model and motions and pick the first state.
void logJam_PlayerInit(omObjData *obj) {
    LogJamPlayerSetup *work;
    LogJamMgObjData *data;
    s16 chr;
    s16 player;
    s32 model;
    s32 motion;
    s32 k;
    s16 i;

    work = (LogJamPlayerSetup *)logJam_PtrGet(obj);
    player = work->player;
    work->chr = chr = GwPlayer[player].chr;
    work->pad = GwPlayer[player].pad;
    work->isCpu = GwPlayer[player].stat & 1;
    work->level = GwPlayer[player].cpu_difficulty;
    model = CharModelFileTbl[chr][0];
    motion = CharModelFileTbl[chr][2];
    MgPlayerCreate(obj, model, motion, player, 0x6A9, 0x299);
    data = obj->data;
    data->flags &= ~1;
    data->unkEC = 0;
    if (work->role == 1) {
        // 0x340000 is the chopper's axe ("ono")
        obj->model[2] = ModelRead3(0x340000, 0xB9);
        Hu3DModelAttrChange(obj->model[2], 0x4000, 0x4000);
        Hu3DModelHookSet(obj->model[2], obj->model[0], logJam_HookName);
        for (i = 0; i < 3; i++) {
            obj->model[i + 3] = logJam_LogModelLink(i, 0);
            Hu3DModelAttrChange(obj->model[i + 3], 4, 4);
            Hu3DModelAttrChange(obj->model[i + 3], 0x4000, 0x4000);
            Hu3DModelHookSet(obj->model[i + 3], obj->model[2], "m219-item-f");
        }
    } else {
        for (i = 0; i < 3; i++) {
            obj->model[i + 3] = logJam_LogModelLink(i, 0);
            Hu3DModelAttrChange(obj->model[i + 3], 4, 4);
            Hu3DModelAttrChange(obj->model[i + 3], 0x4000, 0x4000);
            Hu3DModelHookSet(obj->model[i + 3], obj->model[0], logJam_HookName);
        }
    }
    obj->model[6] = ModelRead3(8, 0x68D);
    Hu3DModelScaleSet(obj->model[6], 0.5f, 0.5f, 0.5f);
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 1, HuCharDataIdGet(chr, 4), 1, 0x13);
    MgPlayerMotionRegisterData(obj, 2, HuCharDataIdGet(chr, 6), 1, 0x1B);
    if (work->role == 1) {
        MgPlayerMotionRegisterData(obj, 3, HuCharDataIdGet(chr, 0x74), 0, 0x14);
        MgPlayerMotionRegisterData(obj, 4, HuCharDataIdGet(chr, 0x75), 0, 0xA);
        MgPlayerMotionRegisterData(obj, 5, HuCharDataIdGet(chr, 0x81), 0, 8);
        MgPlayerMotionRegisterData(obj, 6, HuCharDataIdGet(chr, 0x76), 1, 0);
    } else {
        MgPlayerMotionRegisterData(obj, 7, HuCharDataIdGet(chr, 0x77), 0, 0x1E);
        MgPlayerMotionRegisterData(obj, 8, HuCharDataIdGet(chr, 0x78), 0, 0x28);
    }
    if (chr == 5) {
        MgPlayerMotionRegisterData(obj, 9, HuCharDataIdGet(chr, 0x31), 1, 0x78);
        work->winVoice = logJam_CharDir[chr] | 0x31;
    } else if (chr == 1 || chr == 6) {
        MgPlayerMotionRegisterData(obj, 9, HuCharDataIdGet(chr, logJam_MotionFile[0]), 1, 0x78);
        work->winVoice = logJam_CharDir[chr] | logJam_MotionFile[0];
    } else {
        k = rand8() & 1;
        MgPlayerMotionRegisterData(obj, 9, HuCharDataIdGet(chr, logJam_MotionFile[k]), 1, 0x78);
        work->winVoice = logJam_CharDir[chr] | logJam_MotionFile[k];
    }
    MgPlayerMotionRegisterData(obj, 0xA, HuCharDataIdGet(chr, logJam_MotionFile[2]), 1, 0x78);
    work->result = -1;
    work->timer = 0;
    work->step = 0;
    work->log = -1;
    work->button = -1;
    work->pressed = -1;
    work->velY = 0;
    work->duration = 0;
    work->comTimer = 0;
    work->comInterval = 10;
    work->comButtons = 0;
    work->comWrongs = 0;
    work->comMaxWrongs = 4 - work->level;
    if (work->role == 0) {
        work->state = 0;
        logJam_MotionShift(obj, 0, 5);
        work->motion = 0;
    } else {
        work->state = 5;
        logJam_MotionSet(obj, 4, 7);
        work->motion = 4;
    }
    work->unused34 = 0;
    obj->func = (omObjFunc)logJam_PlayerUpdate;
}

// Per-frame housekeeping of a player: shadow model and motion changes.
void logJam_PlayerUpdate(omObjData *obj) {
    LogJamPlayerTimer *work = (LogJamPlayerTimer *)logJam_PtrGet(obj);

    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    work->timer++;
    logJam_MotionShiftCheck(obj);
    logJam_ShadowUpdate(obj);
}

extern s32 logJam_HeldModelNo[];

// Remove the held log models of all players.
void logJam_PlayersModelKill(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (MgPlayerObjs[i]->model[logJam_HeldModelNo[j]] != -1) {
                Hu3DModelKill(MgPlayerObjs[i]->model[logJam_HeldModelNo[j]]);
                MgPlayerObjs[i]->model[logJam_HeldModelNo[j]] = -1;
            }
        }
    }
}

typedef struct LogJamPlayerAct {
    /* 0x00 */ s16 slot;
    /* 0x02 */ char unk02[4];
    /* 0x06 */ s16 result;
    /* 0x08 */ s16 state;
    /* 0x0A */ s16 step;
    /* 0x0C */ s16 timer;
    /* 0x0E */ s16 duration;
    /* 0x10 */ f32 velY;
    /* 0x14 */ u32 winVoice;
    /* 0x18 */ s16 player;
    /* 0x1A */ s16 pad;
    /* 0x1C */ s16 chr;
    /* 0x1E */ s16 isCpu;
    /* 0x20 */ char unk20[2];
    /* 0x22 */ s16 log;
    /* 0x24 */ s16 button;
    /* 0x26 */ s16 pressed;
} LogJamPlayerAct;

typedef struct LogJamTosserView {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ s32 stateAndStep;
} LogJamTosserView;

extern Vec logJam_ResultPos[];
extern s32 logJam_WinVoice[];
extern s32 logJam_LoseVoice[];
void logJam_ComChopperInput(omObjData *obj, LogJamComTeamView *ctx);
s16 logJam_AirFramesGet(f32 speed, f32 decel);
s16 logJam_LogCreate(s16 kind, s16 part);
void logJam_LogPosSet(s16 index, f32 x, f32 y, f32 z);
void logJam_LogRotSet(s16 index, f32 xz, f32 y, f32 z);
void logJam_LogSplit(s16 index);
f32 logJam_Lerp(f32 t, f32 from, f32 to);
void logJam_MotionShiftAt(omObjData *obj, s16 motion, s16 value);
void logJam_MotionStop(omObjData *obj);
void logJam_HookWorldMtxGet(omObjData *obj, s32 nodeName, s32 out);
void MgPlayerEffectPlay(omObjData *, s32, f32, f32, f32, f32, s32);

extern Vec logJam_TossPos[];
extern f32 logJam_CharHeight[];
void logJam_ComTosserInput(omObjData *obj, LogJamComTeamView *ctx);
f32 logJam_AngleLerp(f32 t, f32 from, f32 to);
s32 logJam_MissFxStart(Vec *pos, Vec *vel, Vec *scale, f32 speed, RGBA *color);

// State machine of the player who tosses logs.
void logJam_TosserUpdate(omObjData *obj, LogJamTeamWork *team) {
    f32 mtx[4][4];
    Vec scale = logJam_PuffScale;
    Vec pos;
    f32 t = 0.0f;
    LogJamPlayerAct *work = (LogJamPlayerAct *)logJam_PtrGet(obj);
    HmfModel *model = &HmfModelData[obj->model[0]];
    LogJamPlayerAct *chopper = team->chopperSlot;
    s32 pressed;

    if (work->isCpu != 0) {
        logJam_ComTosserInput(obj, (LogJamComTeamView *)team);
    }
    if (MgFlowStateGet() == 3 && work->state < 13) {
        work->state = 13;
        work->timer = 0;
    }
    if (*(s32 *)&work->state != 0x10000 && work->state < 13) {
        obj->rot.y = logJam_AngleApproach(logJam_PlayerRotY[work->slot], obj->rot.y, 10.0f);
    }
    switch (work->state) {
        case 0:
            if (work->timer >= 3.0f && MgFlowStateGet() == 2) {
                logJam_MotionShift(obj, 7, 5);
                HuAudFXPlayPlayerChecked(0x38A, work->player);
                work->state = 1;
                work->step = 0;
                work->timer = 0;
            }
            break;
        case 1:
            if (work->step == 0) {
                t = work->timer / 14.0f;
                if (t < 0.0f) {
                    t = 0.0f;
                } else if (t > 1.0f) {
                    t = 1.0f;
                }
                obj->rot.y = logJam_AngleLerp(logJam_PlayerRotY[work->slot], 0.0f, t);
                if (model->nextMotionNo == 0xFF && model->motionTime >= 14.0f && model->motionNo == obj->motion[7]) {
                    work->button = (u8)(rand8() % 3);
                    Hu3DModelAttrChange(obj->model[work->button + 3], 4, 0);
                    work->step++;
                    work->timer = 0;
                }
            } else {
                if (model->nextMotionNo == 0xFF && model->motionTime >= 29.0f && model->motionNo == obj->motion[7]) {
                    work->state = 2;
                    work->step = 0;
                    work->timer = 0;
                }
            }
            break;
        case 2:
            if ((HuPadBtnDown[work->pad] & 0xE000) && team->log == -1 && chopper->log == -1 && (chopper->state == 6 || chopper->state == 7)) {
                switch (HuPadBtnDown[work->pad]) {
                    case 0x8000:
                        pressed = 0;
                        break;
                    case 0x4000:
                        pressed = 1;
                        break;
                    case 0x2000:
                        pressed = 2;
                        break;
                    default:
                        pressed = 3;
                        break;
                }
                if (pressed == work->button) {
                    logJam_MotionShift(obj, 8, 5);
                    work->state = 3;
                } else {
                    logJam_MotionSet(obj, 8, 0);
                    model->motionTime = 0.0f;
                    model->motionSpeed = 0.0f;
                    omVibrate(work->player, 2, 3, 10);
                    work->state = 4;
                }
                work->step = 0;
                work->timer = 0;
            }
            break;
        case 4:
            if (work->step == 0) {
                model->motionTime += 2.0f;
                if (model->motionTime >= 10.0f) {
                    pos.x = obj->trans.x;
                    pos.y = obj->trans.y + logJam_CharHeight[work->chr];
                    pos.z = obj->trans.z;
                    logJam_MissFxStart(&pos, NULL, NULL, 1.0f, NULL);
                    work->step++;
                }
            } else if (!(work->step & 1)) {
                model->motionTime += 2.0f;
                if (model->motionTime >= 6.0f) {
                    work->step++;
                }
            } else {
                model->motionTime -= 2.0f;
                if (model->motionTime <= 0.0f) {
                    if (work->step == 1 || work->step == 5 || work->step == 9) {
                        pos.x = obj->trans.x;
                        pos.y = obj->trans.y + logJam_CharHeight[work->chr];
                        pos.z = obj->trans.z;
                        logJam_MissFxStart(&pos, NULL, NULL, 1.0f, NULL);
                    }
                    work->step++;
                }
            }
            if (work->step >= 9) {
                logJam_MotionStop(obj);
                model->motionTime = 0.0f;
                work->state = 2;
                work->step = 0;
                work->timer = 0;
            }
            break;
        case 3:
            if (work->step == 0) {
                if (model->nextMotionNo == 0xFF && model->motionNo == obj->motion[8]) {
                    t = model->motionTime / 20.0f;
                }
                if (t < 0.0f) {
                    t = 0.0f;
                } else if (t > 1.0f) {
                    t = 1.0f;
                }
                obj->trans.x = logJam_Lerp(t, logJam_PlayerPos[work->slot].x, logJam_TossPos[work->slot].x);
                obj->trans.z = logJam_Lerp(t, logJam_PlayerPos[work->slot].z, logJam_TossPos[work->slot].z);
                if (model->nextMotionNo == 0xFF && model->motionTime >= 19.0f && model->motionNo == obj->motion[8]) {
                    Hu3DModelAttrChange(obj->model[work->button + 3], 4, 4);
                    work->log = logJam_LogCreate(work->button, 0);
                    logJam_LogPosSet(work->log, logJam_StumpPos[team->side].x, logJam_StumpPos[team->side].y, logJam_StumpPos[team->side].z);
                    logJam_LogRotSet(work->log, 0.0f, 0.0f, 0.0f);
                    team->log = work->log;
                    team->logKind = work->button;
                    team->frame = 0;
                    work->button = -1;
                    work->log = -1;
                    omVibrate(work->player, 10, 0, 10);
                    work->step++;
                    work->timer = 0;
                }
            } else {
                if (model->nextMotionNo == 0xFF && model->motionNo == obj->motion[8]) {
                    t = (model->motionTime - 19.0f) / 20.0f;
                }
                if (t < 0.0f) {
                    t = 0.0f;
                } else if (t > 1.0f) {
                    t = 1.0f;
                }
                obj->trans.x = logJam_Lerp(t, logJam_TossPos[work->slot].x, logJam_PlayerPos[work->slot].x);
                obj->trans.z = logJam_Lerp(t, logJam_TossPos[work->slot].z, logJam_PlayerPos[work->slot].z);
                if (model->nextMotionNo == 0xFF && model->motionTime >= 39.0f && model->motionNo == obj->motion[8]) {
                    logJam_MotionShift(obj, 0, 5);
                    work->state = 0;
                    work->step = 0;
                    work->timer = 0;
                }
            }
            break;
        case 13:
            if (work->button != -1) {
                Hu3DModelAttrChange(obj->model[work->button + 3], 4, 4);
                logJam_HookWorldMtxGet(obj, (s32)logJam_HookName, (s32)mtx);
                logJam_PuffStart((Vec *)mtx[3], NULL, &scale, 1.0f, (RGBA *)&logJam_DustColor);
                work->button = -1;
                work->log = -1;
            }
            logJam_MotionShift(obj, 0, 5);
            work->state = 14;
        case 14:
            obj->rot.y = logJam_AngleApproach(0.0f, obj->rot.y, 10.0f);
            obj->trans.x = logJam_Approach(logJam_PlayerPos[work->slot].x, obj->trans.x, 10.0f);
            obj->trans.z = logJam_Approach(logJam_PlayerPos[work->slot].z, obj->trans.z, 10.0f);
            if (MgFlowStateGet() == 4) {
                logJam_MotionShift(obj, 1, 5);
                work->velY = 32.0f;
                work->duration = logJam_AirFramesGet(32.0f, 1.6333001f);
                work->state = 15;
                work->timer = 0;
            }
            break;
        case 15:
            t = (f32)work->timer / (f32)work->duration;
            if (t > 1.0f) {
                t = 1.0f;
            } else if (t < 0.0f) {
                t = 0.0f;
            }
            if (work->timer == 6) {
                logJam_MotionShift(obj, 2, 6);
            } else if (work->timer == work->duration - 10) {
                logJam_MotionShift(obj, 1, 7);
            }
            obj->trans.x = logJam_Lerp(t, logJam_PlayerPos[work->slot].x, logJam_ResultPos[work->slot].x);
            obj->trans.z = logJam_Lerp(t, logJam_PlayerPos[work->slot].z, logJam_ResultPos[work->slot].z);
            obj->trans.y += work->velY;
            work->velY -= 1.6333001f;
            if (obj->trans.y <= 0.0f) {
                logJam_MotionShift(obj, 0, 5);
                obj->trans.y = 0.0f;
                work->state = 16;
                work->timer = 0;
            }
            break;
        case 16:
            work->state = 17;
            work->timer = 0;
            break;
        case 17:
            if (work->result != -1) {
                switch (work->result) {
                    case 0:
                        logJam_MotionShift(obj, 9, 5);
                        HuCharTexAnimLoad(obj->model[0], 2, work->chr, logJam_WinVoice[work->chr]);
                        CharVoicePlayPanPlayer(work->winVoice, -1, work->player);
                        break;
                    case 1:
                        logJam_MotionShift(obj, 10, 5);
                        HuCharTexAnimLoad(obj->model[0], 2, work->chr, logJam_LoseVoice[work->chr]);
                        break;
                }
                work->result = -1;
            }
            break;
    }
}

// State machine of the player who chops logs.
void logJam_ChopperUpdate(omObjData *obj, LogJamTeamWork *team) {
    f32 mtx[4][4];
    Vec scale = logJam_PuffScale;
    LogJamPlayerAct *work = (LogJamPlayerAct *)logJam_PtrGet(obj);
    HmfModel *model = &HmfModelData[obj->model[0]];
    LogJamTosserView *tosser = team->tosserSlot;
    s32 button;
    f32 t;
    f32 endFrame;

    if (work->isCpu != 0) {
        logJam_ComChopperInput(obj, (LogJamComTeamView *)team);
    }
    if (MgFlowStateGet() == 3 && work->state < 13) {
        work->state = 13;
        work->timer = 0;
    }
    switch (work->state) {
        case 5:
            if (MgFlowStateGet() == 2) {
                logJam_MotionShift(obj, 3, 7);
                work->state = 6;
                work->step = 0;
                work->timer = 0;
            }
            break;
        case 6:
            if (model->nextMotionNo == 0xFF && model->motionTime >= 19.0f && model->motionNo == obj->motion[3]) {
                work->state = 7;
                work->step = 0;
                work->timer = 0;
            }
            break;
        case 7:
            if ((HuPadBtnDown[work->pad] & 0xE000) && tosser->stateAndStep != 0x30000) {
                if (HuPadBtnDown[work->pad] == 0x8000) {
                    work->pressed = 0;
                } else if (HuPadBtnDown[work->pad] == 0x4000) {
                    work->pressed = 1;
                } else if (HuPadBtnDown[work->pad] == 0x2000) {
                    work->pressed = 2;
                } else {
                    work->pressed = 3;
                }
                if (work->log == 0x20) {
                    button = work->button;
                } else {
                    button = team->logKind;
                }
                HuAudFXPlayPlayerChecked(0x38D, work->player);
                if (button == -1 || button == work->pressed) {
                    logJam_MotionShift(obj, 4, 2);
                    work->state = 8;
                } else {
                    logJam_MotionShift(obj, 5, 2);
                    work->state = 9;
                }
                work->step = 0;
                work->timer = 0;
            }
            break;
        case 8:
            if (work->log == 0x20) {
                button = work->button;
            } else {
                button = team->logKind;
            }
            endFrame = 9.0f;
            if (model->nextMotionNo == 0xFF && model->motionTime >= endFrame && model->motionNo == obj->motion[4]) {
                if (button == -1) {
                    HuAudFXPlayPlayerChecked(0x38C, work->player);
                    work->state = 12;
                    work->step = 0;
                    work->timer = 0;
                    logJam_MotionShift(obj, 6, 5);
                    MgPlayerEffectPlay(obj, 6, logJam_StumpPos[team->side].x, logJam_StumpPos[team->side].y, logJam_StumpPos[team->side].z, 0.0f, 0);
                } else {
                    HuAudFXPlayPlayerChecked(0x38B, work->player);
                    omVibrate(work->player, 10, 0, 10);
                    work->state = 10;
                    work->step = 0;
                    work->timer = 0;
                    if (team->log != -1) {
                        work->log = team->log;
                        team->logKind = -1;
                        team->log = -1;
                        team->frame = 0;
                    } else {
                        Hu3DModelAttrChange(obj->model[work->button + 3], 4, 4);
                        work->log = -1;
                        work->button = -1;
                        work->log = logJam_LogCreate(button, 0);
                        logJam_LogPosSet(work->log, logJam_StumpPos[team->side].x, logJam_StumpPos[team->side].y, logJam_StumpPos[team->side].z);
                        logJam_LogRotSet(work->log, 0.0f, 0.0f, 0.0f);
                    }
                    if (work->log != -1) {
                        logJam_LogSplit(work->log);
                        work->button = -1;
                        work->log = -1;
                    }
                    if (MgFlowStateGet() == 2) {
                        team->score++;
                    }
                }
            }
            break;
        case 9:
            if (model->nextMotionNo == 0xFF && model->motionTime >= 8.0f && model->motionNo == obj->motion[5]) {
                HuAudFXPlayPlayerChecked(0x38C, work->player);
                work->state = 11;
                work->step = 0;
                work->timer = 0;
                if (team->log != -1) {
                    work->log = 0x20;
                    work->button = team->logKind;
                    Hu3DModelAttrChange(obj->model[work->button + 3], 4, 0);
                    logJam_LogKill(team->log);
                    team->logKind = -1;
                    team->log = -1;
                    team->frame = 0;
                    MgPlayerEffectPlay(obj, 6, logJam_StumpPos[team->side].x, logJam_StumpPos[team->side].y + 50.0, logJam_StumpPos[team->side].z, 0.0f, 0);
                } else {
                    MgPlayerEffectPlay(obj, 6, logJam_StumpPos[team->side].x, logJam_StumpPos[team->side].y, logJam_StumpPos[team->side].z, 0.0f, 0);
                }
                omVibrate(work->player, 2, 2, 20);
                logJam_MotionStop(obj);
            }
            break;
        case 10:
            if (work->timer >= 9.0f) {
                work->state = 5;
                work->step = 0;
                work->timer = 0;
                logJam_MotionShift(obj, 3, 5);
            }
            break;
        case 11:
            if (work->timer >= 15.0f) {
                work->state = 6;
                work->step = 0;
                work->timer = 0;
                logJam_MotionShiftAt(obj, 3, 12);
            }
            break;
        case 12:
            if (work->timer >= 90.0f) {
                logJam_MotionShift(obj, 3, 7);
                work->state = 5;
                work->step = 0;
                work->timer = 0;
            }
            break;
        case 13:
            logJam_HookWorldMtxGet(obj, (s32)logJam_HookName, (s32)mtx);
            // at the end the axe is thrown toward the other team's stump
            team->flyingModel = obj->model[2];
            if (team->flyingModel != -1) {
                HuMtxIdentF((Mtx *)HmfModelData[team->flyingModel].mtx);
                Hu3DMtxTransApply((Mtx *)HmfModelData[team->flyingModel].mtx, 0.0f, -50.0f, 0.0f);
                Hu3DModelAttrChange(team->flyingModel, 0x4000, 0);
                team->timer = 0;
                team->pos.x = mtx[3][0];
                team->pos.z = mtx[3][2];
                team->pos.y = mtx[3][1] + 50.0;
                team->velY = 30.000002f;
                team->rotXVel = (u8)(rand8() % 10) + 40;
                team->rotYVel = 3 - (u8)(rand8() % 6);
            }
            if (work->button != -1) {
                Hu3DModelAttrChange(obj->model[work->button + 3], 4, 4);
                logJam_PuffStart((Vec *)mtx[3], NULL, &scale, 1.0f, (RGBA *)&logJam_DustColor);
                work->button = -1;
                work->log = -1;
            }
            logJam_MotionShift(obj, 0, 5);
            work->state = 14;
        case 14:
            obj->rot.y = logJam_AngleApproach(0.0f, obj->rot.y, 10.0f);
            obj->trans.x = logJam_Approach(logJam_PlayerPos[work->slot].x, obj->trans.x, 10.0f);
            obj->trans.z = logJam_Approach(logJam_PlayerPos[work->slot].z, obj->trans.z, 10.0f);
            if (MgFlowStateGet() == 4) {
                logJam_MotionShift(obj, 1, 5);
                work->velY = 25.0f;
                work->duration = logJam_AirFramesGet(25.0f, 1.6333001f);
                work->state = 15;
                work->timer = 0;
            }
            break;
        case 15:
            t = (f32)work->timer / (f32)work->duration;
            if (t > 1.0f) {
                t = 1.0f;
            } else if (t < 0.0f) {
                t = 0.0f;
            }
            if (work->timer == 6) {
                logJam_MotionShift(obj, 2, 6);
            } else if (work->timer == work->duration - 6) {
                logJam_MotionShift(obj, 1, 6);
            }
            obj->trans.x = logJam_Lerp(t, logJam_PlayerPos[work->slot].x, logJam_ResultPos[work->slot].x);
            obj->trans.z = logJam_Lerp(t, logJam_PlayerPos[work->slot].z, logJam_ResultPos[work->slot].z);
            obj->trans.y += work->velY;
            work->velY -= 1.6333001f;
            if (obj->trans.y <= 0.0f) {
                logJam_MotionShift(obj, 0, 5);
                obj->trans.y = 0.0f;
                work->state = 16;
                work->timer = 0;
            }
            break;
        case 16:
            work->state = 17;
            work->timer = 0;
            break;
        case 17:
            if (work->result != -1) {
                switch (work->result) {
                    case 0:
                        logJam_MotionShift(obj, 9, 5);
                        HuCharTexAnimLoad(obj->model[0], 2, work->chr, logJam_WinVoice[work->chr]);
                        CharVoicePlayPanPlayer(work->winVoice, -1, work->player);
                        break;
                    case 1:
                        logJam_MotionShift(obj, 10, 5);
                        HuCharTexAnimLoad(obj->model[0], 2, work->chr, logJam_LoseVoice[work->chr]);
                        break;
                }
                work->result = -1;
            }
            break;
    }
}

// Computer tosser: press the button of the log held, sometimes a wrong one.
void logJam_ComTosserInput(omObjData *obj, LogJamComTeamView *team) {
    LogJamCpuWork *work = (LogJamCpuWork *)logJam_PtrGet(obj);
    LogJamPartnerView *partner = team->chopperSlot;

    HuPadBtnDown[work->pad] = 0;
    switch (work->state) {
        case 2:
            if (work->comButtons) {
                HuPadBtnDown[work->pad] |= work->comButtons;
                break;
            }
            if (work->comTimer > work->comInterval) {
                // a computer never presses the wrong button when its partner is a person
                if ((u8)(rand8() % 100) < work->level * 13 + 50 || work->comWrongs >= work->comMaxWrongs || partner->isCpu == 0) {
                    switch ((s16)work->button) {
                        case 0:
                            work->comButtons |= 0x8000;
                            break;
                        case 1:
                            work->comButtons |= 0x4000;
                            break;
                        default:
                            work->comButtons |= 0x2000;
                            break;
                    }
                    work->comWrongs = 0;
                } else {
                    switch ((s16)work->button) {
                        case 0:
                            work->comButtons |= 0x2000;
                            break;
                        case 1:
                            work->comButtons |= 0x8000;
                            break;
                        default:
                            work->comButtons |= 0x4000;
                            break;
                    }
                    work->comWrongs++;
                }
                work->comTimer = 0;
                work->comInterval = (u8)(rand8() % 3) + (6 - work->level * 2) * 2;
            }
            break;
        case 1:
        case 3:
        case 4:
            work->comButtons = 0;
            break;
    }
    work->comTimer++;
}

// Computer chopper: press the matching button, sometimes a wrong one.
void logJam_ComChopperInput(omObjData *obj, LogJamComTeamView *team) {
    LogJamCpuWork *work = (LogJamCpuWork *)logJam_PtrGet(obj);
    LogJamPartnerView *partner = team->tosserSlot;
    s16 button;

    HuPadBtnDown[work->pad] = 0;
    if (team->log != -1) {
        button = team->logKind;
    } else {
        button = work->button;
    }
    switch (work->state) {
        case 7:
            if (work->comButtons & 0xE000) {
                HuPadBtnDown[work->pad] |= work->comButtons;
                break;
            }
            if ((work->comTimer > work->comInterval) & (button != -1)) {
                // a computer never presses the wrong button when its partner is a person
                if ((u8)(rand8() % 100) < work->level * 13 + 50 || work->comWrongs >= work->comMaxWrongs || partner->isCpu == 0) {
                    switch (button) {
                        case 0:
                            work->comButtons |= 0x8000;
                            break;
                        case 1:
                            work->comButtons |= 0x4000;
                            break;
                        default:
                            work->comButtons |= 0x2000;
                            break;
                    }
                    work->comWrongs = 0;
                } else {
                    switch (button) {
                        case 0:
                            work->comButtons |= 0x2000;
                            break;
                        case 1:
                            work->comButtons |= 0x8000;
                            break;
                        default:
                            work->comButtons |= 0x4000;
                            break;
                    }
                    work->comWrongs++;
                }
                work->comTimer = 0;
                work->comInterval = (u8)(rand8() % 10) + 16 - work->level * 2;
            }
            break;
        case 8:
        case 9:
            work->comButtons = 0;
            break;
    }
    work->comTimer++;
}

// TRUE when all four players are in the given state.
s16 logJam_PlayersAllState(s16 value) {
    s32 i;
    LogJamSlot *slot;

    for (i = 0, slot = logJam_Slot; i < 4; i++, slot++) {
        if (slot->state != value) {
            return 0;
        }
    }
    return 1;
}

// Number of frames a jump with this speed and gravity lasts.
s16 logJam_AirFramesGet(f32 speed, f32 decel) {
    f32 dist = 0.0f;
    s32 count = 0;

    do {
        dist += speed;
        speed -= decel;
        count++;
    } while (dist > 0.0f);
    return count;
}

void logJam_LogUpdate(omObjData *obj);

// Create the pool of logs and the object that updates them.
void logJam_LogInit(void) {
    LogJamLog *log;
    s32 i;

    log = logJam_Log = HuMemAllocTag(32 * sizeof(LogJamLog), 0x7918);
    for (i = 0; i < 32; i++, log++) {
        log->id = i;
        log->model[0] = -1;
        log->model[1] = -1;
        log->model[2] = -1;
        log->active = 0;
        log->kind = 0;
        log->state = 0;
        log->timer = 0;
        log->pos.x = log->pos.y = log->pos.z = 0.0f;
        log->rot.x = log->rot.y = log->rot.z = 0.0f;
        log->vel.x = log->vel.y = log->vel.z = 0.0f;
        memset(&log->half, 0, sizeof(log->half));
        memset(&log->rock, 0, sizeof(log->rock));
        log->func = 0;
    }
    logJam_LogObj = omAddObj(0x18, 0, 0, -1, logJam_LogUpdate);
    omSetStatBit(logJam_LogObj, 0xA0);
}

extern u8 omAllPauseF;

// Update every log in use, flashing those about to disappear.
void logJam_LogUpdate(omObjData *obj) {
    LogJamLog *log;
    s32 i;
    s32 j;

    for (i = 0, log = logJam_Log; i < 32; i++, log++) {
        if (log->active == 0) {
            continue;
        }
        switch (log->state) {
            case 0:
                break;
            case 1:
                if ((log->timer & 1) || omPauseChk() + omAllPauseF != 0) {
                    for (j = 0; j < 3; j++) {
                        if (log->model[j] != -1) {
                            Hu3DModelAttrChange(log->model[j], 4, 0);
                        }
                    }
                } else {
                    for (j = 0; j < 3; j++) {
                        if (log->model[j] != -1) {
                            Hu3DModelAttrChange(log->model[j], 4, 4);
                        }
                    }
                }
                if (log->timer >= 30.0f) {
                    log->timer = 0;
                    log->state++;
                }
                break;
            default:
                logJam_LogKill(log->id);
                continue;
        }
        if (log->func != NULL && omPauseChk() + omAllPauseF == 0) {
            log->func(log);
        }
        if (log->active == 0) {
            continue;
        }
        if (log->model[0] != -1) {
            Hu3DModelPosSet(log->model[0], log->pos.x, log->pos.y, log->pos.z);
            Hu3DModelRotSet(log->model[0], log->rot.x, log->rot.y, log->rot.z);
        }
        if (omPauseChk() + omAllPauseF == 0) {
            log->timer++;
        }
    }
}

// Take a free log of a kind and part (whole, first half, second half).
s16 logJam_LogCreate(s16 kind, s16 part) {
    LogJamLog *log;
    s32 i;

    if (logJam_Log == NULL) {
        return -1;
    }
    for (i = 0, log = logJam_Log; i < 32; i++, log++) {
        if (log->active == 0) {
            log->model[0] = logJam_LogModelLink(kind, part);
            if (log->model[0] != -1) {
                Hu3DModelAttrChange(log->model[0], 4, 0);
            }
            log->active = 1;
            log->kind = kind;
            log->state = 0;
            log->timer = 0;
            return i;
        }
    }
    return -1;
}

// Log by number.
LogJamLog *logJam_LogGet(s16 index) {
    if (logJam_Log == NULL) {
        return NULL;
    }
    return &logJam_Log[index];
}

// Set a log's position.
void logJam_LogPosSet(s16 index, f32 x, f32 y, f32 z) {
    LogJamLog *log;

    if (logJam_Log != NULL) {
        log = &logJam_Log[index];
        if (log->active != 0) {
            log->pos.x = x;
            log->pos.y = y;
            log->pos.z = z;
        }
    }
}

// Set a log's rotation.
void logJam_LogRotSet(s16 index, f32 xz, f32 y, f32 z) {
    LogJamLog *log;

    if (logJam_Log != NULL) {
        log = &logJam_Log[index];
        if (log->active != 0) {
            log->rot.x = xz;
            log->rot.y = y;
            log->rot.z = xz;
        }
    }
}

// Remove all logs and free the pool.
void logJam_LogClose(void) {
    LogJamLog *log;
    s32 i;

    if (logJam_Log != NULL) {
        for (i = 0, log = logJam_Log; i < 32; i++, log++) {
            if (log->active != 0) {
                logJam_LogKill(i);
            }
        }
        HuMemFree(logJam_Log);
        logJam_Log = NULL;
        logJam_LogObj->func = NULL;
    }
}

// Remove one log.
void logJam_LogKill(s16 index) {
    LogJamLog *log;
    s32 i;

    if (logJam_Log != NULL) {
        log = &logJam_Log[index];
        if (log->active != 0) {
            for (i = 0; i < 3; i++) {
                if (log->model[i] != -1) {
                    Hu3DModelKill(log->model[i]);
                    log->model[i] = -1;
                }
            }
            log->kind = log->state = log->timer = log->active = 0;
            log->pos.x = log->pos.y = log->pos.z = 0.0f;
            log->rot.x = log->rot.y = log->rot.z = 0.0f;
            log->vel.x = log->vel.y = log->vel.z = 0.0f;
            memset(&log->half, 0, sizeof(log->half));
            memset(&log->rock, 0, sizeof(log->rock));
            log->func = 0;
        }
    }
}

extern LogJamColor logJam_PuffColor;
extern const Vec logJam_ZeroVec;
extern const Vec logJam_HalfPuffScale;
void logJam_LogHalfUpdate(LogJamLog *log);

// Replace a log with its two halves.
void logJam_LogSplit(s16 index) {
    Vec pos = logJam_ZeroVec;
    Vec scale = logJam_HalfPuffScale;
    LogJamLog *log;
    s32 kind;
    f32 x;
    f32 y;
    f32 z;
    s32 i;
    s16 id;

    if (logJam_Log == NULL) {
        return;
    }
    log = &logJam_Log[index];
    if (log->active == 0) {
        return;
    }
    kind = log->kind;
    x = log->pos.x;
    y = log->pos.y;
    z = log->pos.z;
    pos.x = log->pos.x;
    pos.y = log->pos.y;
    pos.z = log->pos.z;
    logJam_PuffStart(&pos, NULL, &scale, 1.0f, (RGBA *)&logJam_PuffColor);
    logJam_LogKill(index);
    for (i = 0; i < 2; i++) {
        id = logJam_LogCreate(kind, i + 1);
        if (id != -1) {
            log = &logJam_Log[id];
            log->pos.x = x;
            log->pos.y = y;
            log->pos.z = z;
            log->half.side = i;
            log->half.step = 0;
            log->func = logJam_LogHalfUpdate;
            log->func(log);
        }
    }
}

const Vec logJam_ZeroVec = { 0.0f, 0.0f, 0.0f };

const Vec logJam_HalfPuffScale = { 0.5f, 0.5f, 0.5f };

// Let a half fly off, fall and rock on the ground.
void logJam_LogHalfUpdate(LogJamLog *log) {
    Vec pos = logJam_ZeroVec;
    Vec scale = logJam_HalfPuffScale;
    f32 amp;

    switch (log->half.step) {
        case 0:
            if (log->half.side == 0) {
                log->vel.x = ((f32)(u8)(rand8() % 100) * 0.01 * 0.02 + 0.03f) * 100.0;
                log->rock.rotVel = -((f32)(u8)(rand8() % 100) * 0.01 * 0.75 + 4.0);
                log->rock.restRot = -90.0f;
            } else {
                log->vel.x = -(((f32)(u8)(rand8() % 100) * 0.01 * 0.02 + 0.03f) * 100.0);
                log->rock.rotVel = (f32)(u8)(rand8() % 100) * 0.01 * 0.75 + 4.0;
                log->rock.restRot = 90.0f;
            }
            log->vel.y = (f32)(u8)(rand8() % 100) * 0.01 * 2.0 + 0.11f * 100.0;
            log->vel.z = (f32)(u8)(rand8() % 100) * 0.01 * (0.0125f * 100.0) + 0.00625f * 100.0;
            log->half.step++;
            break;
        case 1:
            log->rot.z += log->rock.rotVel;
            log->vel.y -= 1.6333001f;
            if (log->pos.y <= 0.0f) {
                log->pos.y = 0.0f;
                log->vel.x = log->vel.y = log->vel.z = 0.0f;
                log->rock.amplitude = 20.0f;
                log->rock.decay = 1.0f;
                log->rock.angle = 0.0f;
                log->rock.speed = 55.0f;
                log->half.step++;
                pos.x = log->pos.x;
                pos.y = log->pos.y;
                pos.z = log->pos.z;
                logJam_PuffStart(&pos, NULL, &scale, 1.0f, (RGBA *)&logJam_PuffColor);
            }
            break;
        case 2:
            log->rock.angle += log->rock.speed;
            if (log->rock.angle >= 360.0f) {
                log->rock.angle -= 360.0f;
            }
            amp = log->rock.amplitude - log->rock.decay;
            if (amp > 0.0f) {
                log->rock.amplitude = amp;
            } else {
                log->rock.amplitude = 0.0f;
            }
            log->rot.z = sindf(log->rock.angle) * log->rock.amplitude + log->rock.restRot;
            if (log->state == 0) {
                log->state = 1;
            }
            break;
    }
    log->pos.x += log->vel.x;
    log->pos.y += log->vel.y;
    log->pos.z += log->vel.z;
}

// Load the nine log models (three kinds, whole and two halves).
void logJam_LogModelLoad(void) {
    s32 i;

    logJam_LogModel = HuMemAllocTag(9 * sizeof(s16), 31000);
    for (i = 0; i < 9; i++) {
        logJam_LogModel[i] = ModelRead3(logJam_LogModelFile[i], 0xBD);
    }
}

// Make a copy of one log model.
s16 logJam_LogModelLink(s16 kind, s16 part) {
    if (logJam_LogModel == NULL) {
        return -1;
    }
    return Hu3DModelLink(logJam_LogModel[kind * 3 + part]);
}

// Remove the log models.
void logJam_LogModelKill(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        Hu3DModelKill(logJam_LogModel[i]);
    }
    HuMemFree(logJam_LogModel);
    logJam_LogModel = NULL;
}

// Create the background object.
void logJam_BgCreate(void) {
    omObjData *obj = omAddObj(1, 16, 0, -1, logJam_BgInit);

    MgFloorObjs[MgFloorObjNum++] = obj;
}

typedef struct LogJamCloud {
    /* 0x00 */ s16 index;
    /* 0x02 */ s16 group;
    /* 0x04 */ s16 angle;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ f32 scale;
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 scaleX;
    /* 0x18 */ f32 scaleY;
    /* 0x1C */ f32 speed;
    /* 0x20 */ s32 unused20;
} LogJamCloud; // sizeof 0x24

extern LogJamCloud *logJam_Cloud;

typedef struct LogJamXY {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} LogJamXY;

extern f32 logJam_CloudScale[];
extern LogJamXY logJam_CloudPos[];
s32 logJam_SprFileLoad(s32 file);
void logJam_CloudUpdate(omObjData *obj);

// Create the scenery models, the backdrop sprites and the clouds.
void logJam_BgInit(omObjData *obj) {
    LogJamCloud *cloud;
    s16 model;
    s16 grp;
    s16 i;
    s16 j;

    // two stumps ("kirikabu") and two bundles of firewood ("makitaba")
    model = ModelRead3(0x340001, 0xA9);
    obj->model[1] = model;
    Hu3DModelPosSet(model, -100.0f, 0.0f, 115.0f);
    model = Hu3DModelLink(model);
    obj->model[2] = model;
    Hu3DModelPosSet(model, 100.0f, 0.0f, 115.0f);
    model = ModelRead3(0x340002, 0x89);
    obj->model[3] = model;
    Hu3DModelPosSet(model, -230.0f, 0.0f, 195.0f);
    model = Hu3DModelLink(model);
    obj->model[4] = model;
    Hu3DModelPosSet(model, 230.0f, 0.0f, 195.0f);
    logJam_SprData->backSprite = logJam_SprFileLoad(0x34000C);
    grp = HuSprGrpCreate(3, 0);
    HuSprResSet(grp, 0, logJam_SprData->backSprite, 0);
    HuSprPosSet(grp, 0, 160, 120);
    HuSprAnmModeSet(grp, 0, 0);
    HuSprImageSet(grp, 0, 0);
    HuSprAttrSet(grp, 0, 0x4000580C);
    HuSprPriSet(grp, 0, 0xFF00);
    HuSprResSet(grp, 1, logJam_SprData->shadeSprite = logJam_SprFileLoad(0x340010), 0);
    HuSprPosSet(grp, 1, 0, 40);
    HuSprAnmModeSet(grp, 1, 0);
    HuSprImageSet(grp, 1, 0);
    HuSprAttrSet(grp, 1, 0x4000580C);
    HuSprPriSet(grp, 1, 0xFF01);
    HuSprAlphaSet(grp, 1, 200);
    HuSprResSet(grp, 2, logJam_SprData->frontSprite = logJam_SprFileLoad(0x34000D), 0);
    HuSprPosSet(grp, 2, 0, 0);
    HuSprAnmModeSet(grp, 2, 0);
    HuSprImageSet(grp, 2, 0);
    HuSprAttrSet(grp, 2, 0x403C);
    HuSprPriSet(grp, 2, 0xFFFF);
    logJam_SprData->cloudSprite = logJam_SprFileLoad(0x34000E);
    logJam_SprData->cloudShadeSprite = logJam_SprFileLoad(0x340011);
    logJam_Cloud = HuMemAllocTag(0xB4, 0x7918);
    cloud = logJam_Cloud;
    for (i = 0; i < 5; i++, cloud++) {
        cloud->index = i;
        cloud->group = HuSprGrpCreate(2, 0);
        cloud->angle = rand8() % 360;
        cloud->scale = logJam_CloudScale[i];
        cloud->x = logJam_CloudPos[i].x;
        cloud->y = logJam_CloudPos[i].y;
        cloud->scaleX = cloud->scaleY = 1.0f;
        cloud->speed = -0.5f;
        cloud->unused20 = 0;
        for (j = 0; j < 2; j++) {
            if (j == 0) {
                HuSprResSet(cloud->group, 0, logJam_SprData->cloudSprite, 0);
            } else {
                HuSprResSet(cloud->group, j, logJam_SprData->cloudShadeSprite, 0);
                HuSprAlphaSet(cloud->group, j, 0xBE);
            }
            HuSprAnmModeSet(cloud->group, j, 0);
            HuSprImageSet(cloud->group, j, 0);
            HuSprAttrSet(cloud->group, j, 0x2000583C);
            HuSprPosSet(cloud->group, j, cloud->x, cloud->y);
            HuSprScaleSet(cloud->group, j, cloud->scaleX, cloud->scaleY);
            HuSprPriSet(cloud->group, j, i * 2 + j - 0xF1);
        }
    }
    obj->func = (omObjFunc)logJam_CloudUpdate;
}

// Drift and wobble the clouds.
void logJam_CloudUpdate(omObjData *obj) {
    LogJamCloud *cloud;
    HuSprite *spr;
    f32 wave;
    s16 i;

    for (i = 0, cloud = logJam_Cloud; i < 5; i++, cloud++) {
        wave = sindf(cloud->angle);
        cloud->x += cloud->speed * ((f32)(u8)(rand8() % 100) * 0.01 * 0.4f + 0.6f);
        cloud->scaleX = cloud->scale + 0.075f + wave * 0.075f;
        cloud->scaleY = cloud->scale + 0.075f - wave * 0.075f;
        if (cloud->x <= -64.0f) {
            cloud->x += 416.0f;
        } else if (cloud->x > 384.0f) {
            cloud->x -= 320.0f;
        }
        HuSprScaleSet(cloud->group, 0, cloud->scaleX, cloud->scaleY);
        HuSprScaleSet(cloud->group, 1, cloud->scaleX, cloud->scaleY);
        spr = HuSprGet(cloud->group, 0);
        spr->posX = cloud->x;
        spr->posY = cloud->y;
        spr = HuSprGet(cloud->group, 1);
        spr->posX = cloud->x;
        spr->posY = cloud->y;
        cloud->angle += (u8)(rand8() % 7) + 2;
        if (cloud->angle >= 360) {
            cloud->angle -= 360;
        }
    }
}

// Load a sprite image from the data.
s32 logJam_SprFileLoad(s32 file) {
    s16 sprite;
    void *data;

    data = DataRead(file);
    sprite = HuSprResRead(data);
    DataClose(data);
    return sprite & 0xFFFF;
}

extern s16 logJam_TallyX[];
void logJam_TallyUpdate(omObjData *obj);

// Create the tally marks of both teams.
void logJam_TallyCreate(void) {
    LogJamTally *grp;
    s32 i;
    s32 j;
    s32 x;

    logJam_SprData->tallySprite = logJam_SprFileLoad(0x34000F);
    grp = logJam_Tally = HuMemAllocTag(0x18, 0x7918);
    for (i = 0; i < 2; i++, grp++) {
        x = logJam_TallyX[i];
        memset(grp, 0, 0xC);
        grp->index = i;
        grp->group = HuSprGrpCreate(10, 0);
        for (j = 0; j < 10; j++) {
            HuSprResSet(grp->group, j, logJam_SprData->tallySprite, 0);
            HuSprAnmModeSet(grp->group, j, 0);
            HuSprImageSet(grp->group, j, 0);
            HuSprAlphaSet(grp->group, j, 0x100);
            HuSprAttrSet(grp->group, j, 0x9000);
            HuSprPosSet(grp->group, j, x, 0x1C);
            if (i == 0) {
                x += 0x10;
            } else {
                x -= 0x10;
            }
        }
    }
    omAddObj(0x1E, 0, 0, -1, (void *)logJam_TallyUpdate);
}

// Show each team's score as tally marks, growing each new one in.
void logJam_TallyUpdate(omObjData *obj) {
    LogJamTally *p;
    f32 scale;
    s32 i;
    s32 j;
    s16 value;
    s32 tens;
    s16 ones;
    s32 total;

    for (i = 0, p = logJam_Tally; i < 2; i++, p++) {
        value = p->score;
        total = (tens = (s16)(value / 5)) + (s16)(value % 5);
        if (p->shownScore != value) {
            for (j = 0; j < 10; j++) {
                HuSprAlphaSet(p->group, j, 0x100);
                HuSprScaleSet(p->group, j, 1.0f, 1.0f);
            }
            p->timer = 15;
            if (total != 0) {
                p->newMark = total - 1;
            }
        }
        if (p->timer > 0) {
            if (p->timer == 1) {
                scale = 0.0f;
            } else {
                scale = p->timer / 15.0f;
            }
            HuSprAlphaSet(p->group, p->newMark, (s32)((1.0f - scale) * 256.0f));
            HuSprScaleSet(p->group, p->newMark, scale + 1.0f, scale + 1.0f);
            p->timer--;
        }
        for (j = 0; j < 10; j++) {
            if (j < tens) {
                HuSprImageSet(p->group, j, 1);
            } else {
                HuSprImageSet(p->group, j, 0);
            }
            if (j < total) {
                HuSprAttrReset(p->group, j, 0x8000);
            } else {
                HuSprAttrSet(p->group, j, 0x8000);
            }
        }
        p->shownScore = p->score;
    }
}

// Set a team's score.
void logJam_TallySet(s16 team, s16 score) {
    LogJamTally *tally = &logJam_Tally[team];

    tally->score = score;
}

typedef struct LogJamEffect {
    /* 0x00 */ u16 active;
    /* 0x02 */ s16 model;
    /* 0x04 */ LogJamColor color;
    /* 0x08 */ f32 frame;
    /* 0x0C */ f32 speed;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec vel;
    /* 0x28 */ Vec scale;
} LogJamEffect; // sizeof 0x34

extern LogJamEffect *logJam_Puff;
extern LogJamEffect *logJam_MissFx;
void logJam_SprModelFrameSet(u16 modelId, HuSprite_Unk84_Struct *image, u16 frame, RGBA *color);

extern omObjData *logJam_PuffObj;
s32 logJam_SprModelCreate(HuSprite_Unk84_Struct *image, RGBA *color);
s32 logJam_SprModelCopy(HuSprite_Unk84_Struct *image, u16 srcModel, RGBA *color);
void logJam_PuffUpdate(void);

// Create the pool of puff effects.
void logJam_PuffInit(void) {
    HuSprite_Unk84_Struct *spr;
    LogJamEffect *fx;
    s32 i;
    HmfModel *model;

    spr = HuSprResGet(logJam_SprData->puffSprite = logJam_SprFileLoad(0xB));
    logJam_PuffObj = omAddObj(0x1E, 0, 0, -1, logJam_PuffUpdate);
    logJam_Puff = fx = HuMemAllocTag(0x1A0, 0x7918);
    for (i = 0; i < 8; i++, fx++) {
        if (i == 0) {
            fx->model = logJam_SprModelCreate(spr, (RGBA *)&logJam_PuffColor);
        } else {
            fx->model = logJam_SprModelCopy(spr, logJam_Puff->model, (RGBA *)&logJam_PuffColor);
        }
        fx->active = 0;
        fx->color = logJam_PuffColor;
        fx->frame = fx->speed = 0.0f;
        fx->pos.x = fx->pos.y = fx->pos.z = 0.0f;
        fx->vel.x = fx->vel.y = fx->vel.z = 0.0f;
        fx->scale.x = fx->scale.y = fx->scale.z = 0.0f;
        Hu3DModelAttrChange(fx->model, 4, 4);
        model = &HmfModelData[fx->model];
        model->motionTime = 0.0f;
    }
}

// Animate the puff effects.
void logJam_PuffUpdate(void) {
    HuSprite_Unk84_Struct *spr;
    LogJamEffect *fx;
    HmfModel *model;
    s32 i = 0;

    spr = HuSprResGet(logJam_SprData->puffSprite);
    for (fx = logJam_Puff; i < 8; i++, fx++) {
        if (fx->active == 0) {
            continue;
        }
        model = &HmfModelData[fx->model];
        if (model->attr & 4) {
            continue;
        }
        fx->pos.x += fx->vel.x;
        fx->pos.y += fx->vel.y;
        fx->pos.z += fx->vel.z;
        model->pos.x = fx->pos.x;
        model->pos.y = fx->pos.y;
        model->pos.z = fx->pos.z;
        model->scale.x = fx->scale.x;
        model->scale.y = fx->scale.y;
        model->scale.z = fx->scale.z;
        logJam_SprModelFrameSet(fx->model, spr, (s32)fx->frame, (RGBA *)&fx->color);
        fx->frame += fx->speed;
        if ((s32)fx->frame >= spr->imageNum) {
            fx->active = 0;
            fx->frame = 0.0f;
            model->attr |= 4;
        }
    }
}

// Start a puff at a position.
s32 logJam_PuffStart(Vec *pos, Vec *vel, Vec *scale, f32 speed, RGBA *color) {
    HuSprite_Unk84_Struct *spr;
    LogJamEffect *fx;
    HmfModel *model;
    s32 i;

    spr = HuSprResGet(logJam_SprData->puffSprite);
    for (i = 0, fx = logJam_Puff; i < 8; i++, fx++) {
        if (fx->active != 0) {
            continue;
        }
        fx->active = 1;
        model = &HmfModelData[fx->model];
        if (pos != NULL) {
            fx->pos.x = pos->x;
            fx->pos.y = pos->y;
            fx->pos.z = pos->z;
        } else {
            fx->pos.x = fx->pos.y = fx->pos.z = 0.0f;
        }
        if (vel != NULL) {
            fx->vel.x = vel->x;
            fx->vel.y = vel->y;
            fx->vel.z = vel->z;
        } else {
            fx->vel.x = fx->vel.y = fx->vel.z = 0.0f;
        }
        if (scale != NULL) {
            fx->scale.x = scale->x;
            fx->scale.y = scale->y;
            fx->scale.z = scale->z;
        } else {
            fx->scale.x = fx->scale.y = fx->scale.z = 1.0f;
        }
        *(RGBA *)&fx->color = *color;
        fx->speed = speed;
        fx->frame = 0.0f;
        logJam_SprModelFrameSet(fx->model, spr, 0, (RGBA *)&fx->color);
        Hu3DModelAttrChange(fx->model, 4, 0);
        model->motionTime = 0.0f;
        model->pos.x = fx->pos.x;
        model->pos.y = fx->pos.y;
        model->pos.z = fx->pos.z;
        model->scale.x = fx->scale.x;
        model->scale.y = fx->scale.y;
        model->scale.z = fx->scale.z;
        return i;
    }
    return -1;
}

extern omObjData *logJam_MissFxObj;
void logJam_MissFxUpdate(void);

// Create the pool of the effect shown over a tosser who pressed the wrong button.
void logJam_MissFxInit(void) {
    HuSprite_Unk84_Struct *spr;
    LogJamEffect *fx;
    s32 i;
    HmfModel *model;

    spr = HuSprResGet(logJam_SprData->missSprite = logJam_SprFileLoad(0x340012));
    logJam_MissFxObj = omAddObj(0x1E, 0, 0, -1, logJam_MissFxUpdate);
    logJam_MissFx = fx = HuMemAllocTag(0x1A0, 0x7918);
    for (i = 0; i < 8; i++, fx++) {
        if (i == 0) {
            fx->model = logJam_SprModelCreate(spr, (RGBA *)&logJam_PuffColor);
        } else {
            fx->model = logJam_SprModelCopy(spr, logJam_MissFx->model, (RGBA *)&logJam_PuffColor);
        }
        fx->active = 0;
        fx->color = logJam_PuffColor;
        fx->frame = fx->speed = 0.0f;
        fx->pos.x = fx->pos.y = fx->pos.z = 0.0f;
        fx->vel.x = fx->vel.y = fx->vel.z = 0.0f;
        fx->scale.x = fx->scale.y = fx->scale.z = 0.0f;
        Hu3DModelAttrChange(fx->model, 4, 4);
        model = &HmfModelData[fx->model];
        model->motionTime = 0.0f;
    }
}

// Animate the wrong button effect.
void logJam_MissFxUpdate(void) {
    HuSprite_Unk84_Struct *spr;
    LogJamEffect *fx;
    HmfModel *model;
    s32 i = 0;

    spr = HuSprResGet(logJam_SprData->missSprite);
    for (fx = logJam_MissFx; i < 8; i++, fx++) {
        if (fx->active == 0) {
            continue;
        }
        model = &HmfModelData[fx->model];
        if (model->attr & 4) {
            continue;
        }
        fx->pos.x += fx->vel.x;
        fx->pos.y += fx->vel.y;
        fx->pos.z += fx->vel.z;
        model->pos.x = fx->pos.x;
        model->pos.y = fx->pos.y;
        model->pos.z = fx->pos.z;
        model->scale.x = fx->scale.x;
        model->scale.y = fx->scale.y;
        model->scale.z = fx->scale.z;
        logJam_SprModelFrameSet(fx->model, spr, (s32)fx->frame, (RGBA *)&fx->color);
        fx->frame += fx->speed;
        if ((s32)fx->frame >= spr->imageNum) {
            fx->active = 0;
            fx->frame = 0.0f;
            model->attr |= 4;
        }
    }
}

// Start the wrong button effect at a position.
s32 logJam_MissFxStart(Vec *pos, Vec *vel, Vec *scale, f32 speed, RGBA *color) {
    HuSprite_Unk84_Struct *spr;
    LogJamEffect *fx;
    HmfModel *model;
    s32 i;

    spr = HuSprResGet(logJam_SprData->missSprite);
    for (i = 0, fx = logJam_MissFx; i < 8; i++, fx++) {
        if (fx->active != 0) {
            continue;
        }
        fx->active = 1;
        model = &HmfModelData[fx->model];
        if (pos != NULL) {
            fx->pos.x = pos->x;
            fx->pos.y = pos->y;
            fx->pos.z = pos->z;
        } else {
            fx->pos.x = fx->pos.y = fx->pos.z = 0.0f;
        }
        if (vel != NULL) {
            fx->vel.x = vel->x;
            fx->vel.y = vel->y;
            fx->vel.z = vel->z;
        } else {
            fx->vel.x = fx->vel.y = fx->vel.z = 0.0f;
        }
        if (scale != NULL) {
            fx->scale.x = scale->x;
            fx->scale.y = scale->y;
            fx->scale.z = scale->z;
        } else {
            fx->scale.x = fx->scale.y = fx->scale.z = 1.0f;
        }
        if (color != NULL) {
            *(RGBA *)&fx->color = *color;
        } else {
            memset(&fx->color, 0xFF, sizeof(fx->color));
        }
        fx->speed = speed;
        fx->frame = 0.0f;
        logJam_SprModelFrameSet(fx->model, spr, 0, (RGBA *)&fx->color);
        Hu3DModelAttrChange(fx->model, 4, 0);
        model->motionTime = 0.0f;
        model->pos.x = fx->pos.x;
        model->pos.y = fx->pos.y;
        model->pos.z = fx->pos.z;
        model->scale.x = fx->scale.x;
        model->scale.y = fx->scale.y;
        model->scale.z = fx->scale.z;
        return i;
    }
    return -1;
}

extern s32 logJam_CameraTimeLeft;
extern s32 logJam_CameraTime;
extern s32 logJam_CameraMoving;
void logJam_CameraSave(s32);
void logJam_CameraUpdate(void);

// Set up the camera.
void logJam_CameraInit(void) {
    HuCamera *cam;
    s32 i;

    Center.x = 0.0f;
    Center.y = 126.8f;
    Center.z = -0.8f;
    CRot.x = 350.505f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 1062.0f;
    logJam_CameraSave(0);
    logJam_CameraSave(1);
    logJam_CameraMoving = 0;
    logJam_CameraTime = 0;
    logJam_CameraTimeLeft = 0;
    omAddObj(0x1F, 0, 0, -1, logJam_CameraUpdate);
    cam = gCameraList;
    for (i = 1; i < Hu3DBufNum; i++) {
        cam->viewports[i].vp.vscale[0] = cam->viewports[0].vp.vscale[0];
        cam->viewports[i].vp.vscale[1] = cam->viewports[0].vp.vscale[1];
        cam->viewports[i].vp.vscale[2] = cam->viewports[0].vp.vscale[2];
        cam->viewports[i].vp.vtrans[0] = cam->viewports[0].vp.vtrans[0];
        cam->viewports[i].vp.vtrans[1] = cam->viewports[0].vp.vtrans[1];
        cam->viewports[i].vp.vtrans[2] = cam->viewports[0].vp.vtrans[2];
    }
}

typedef struct LogJamCamTest {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 zoom;
    /* 0x1C */ char unk1C[8];
} LogJamCamTest;

extern s32 logJam_CameraDebugMode;
extern s32 logJam_DebugX;
extern s32 logJam_DebugY;
extern char omDbgStrBuf[];
extern s32 fontcolor;
void logJam_CameraMoveTo(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 zoom, s32 time);

// Debug controls for moving the camera.
void logJam_CameraDebug(void) {
    LogJamCamTest cam = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    f32 speed = 1.0f;

    switch (logJam_CameraDebugMode) {
        case 1:
            if ((u16)HuPadBtn[0] & 0x8000) {
                speed = 8.0f;
            }
            if (HuPadBtn[0] & 0x4000) {
                speed = 0.5f;
            }
            if (HuPadBtnDown[0] & 0x1000) {
                Center.x = 0.0f;
                Center.y = 191.2f;
                Center.z = 0.2f;
                CRot.x = -14.5f;
                CRot.y = 0.0f;
                CRot.z = 0.0f;
                CZoom = 1069.0f;
            } else {
                cam.rot.x = (f32)HuPadStkY[0] * 0.125 * speed;
                cam.rot.y = (f32)HuPadStkX[0] * 0.125 * speed;
                if (HuPadBtn[0] & 0x200) {
                    cam.pos.x = speed * 2.0;
                }
                if (HuPadBtn[0] & 0x100) {
                    cam.pos.x = -(speed * 2.0);
                }
                if (HuPadBtn[0] & 0x800) {
                    cam.pos.z = -(speed * 2.0);
                }
                if (HuPadBtn[0] & 0x400) {
                    cam.pos.z = speed * 2.0;
                }
                if (HuPadBtn[0] & 0x8) {
                    cam.pos.y = speed * 2.0;
                }
                if (HuPadBtn[0] & 0x4) {
                    cam.pos.y = -(speed * 2.0);
                }
                if (HuPadBtn[0] & 0x1) {
                    cam.zoom = speed * 2.0;
                }
                if (HuPadBtn[0] & 0x2) {
                    cam.zoom = -(speed * 2.0);
                }
                cam.pos.x += Center.x;
                cam.pos.y += Center.y;
                cam.pos.z += Center.z;
                cam.rot.x += CRot.x;
                cam.rot.y += CRot.y;
                cam.rot.z += CRot.z;
                cam.zoom += CZoom;
                logJam_CameraMoveTo(cam.pos.x, cam.pos.y, cam.pos.z, cam.rot.x, cam.rot.y, cam.rot.z, cam.zoom, 1);
            }
            sprintf(omDbgStrBuf, "CAMERA TEST_MODE");
            print8(logJam_DebugX + 20, logJam_DebugY + 80, omDbgStrBuf);
            sprintf(omDbgStrBuf, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", Center.x, Center.y, Center.z);
            print8(logJam_DebugX + 20, logJam_DebugY + 88, omDbgStrBuf);
            sprintf(omDbgStrBuf, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", CRot.x, CRot.y, CRot.z);
            print8(logJam_DebugX + 20, logJam_DebugY + 96, omDbgStrBuf);
            sprintf(omDbgStrBuf, " ZOOM   %3.3f ", CZoom);
            print8(logJam_DebugX + 20, logJam_DebugY + 104, omDbgStrBuf);
            break;
        case 2:
            if ((HuPadBtn[0] & 0x100) || (HuPadBtn[0] & 0x1)) {
                logJam_DebugX++;
            }
            if (HuPadBtn[0] & 0x202) {
                logJam_DebugX--;
            }
            if (HuPadBtn[0] & 0x404) {
                logJam_DebugY++;
            }
            if (HuPadBtn[0] & 0x808) {
                logJam_DebugY--;
            }
            fontcolor = 8;
            sprintf(omDbgStrBuf, "CAMERA TEST_MODE ");
            print8(logJam_DebugX + 20, logJam_DebugY + 80, omDbgStrBuf);
            sprintf(omDbgStrBuf, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", Center.x, Center.y, Center.z);
            print8(logJam_DebugX + 20, logJam_DebugY + 88, omDbgStrBuf);
            sprintf(omDbgStrBuf, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", CRot.x, CRot.y, CRot.z);
            print8(logJam_DebugX + 20, logJam_DebugY + 96, omDbgStrBuf);
            sprintf(omDbgStrBuf, " ZOOM   %3.3f ", CZoom);
            print8(logJam_DebugX + 20, logJam_DebugY + 104, omDbgStrBuf);
            break;
        case 3:
            logJam_CameraDebugMode = 0;
            break;
    }
    if (HuPadBtnDown[0] & 0x10) {
        if (logJam_CameraDebugMode == 1) {
            osSyncPrintf("CAMERA TEST_MODE \n");
            osSyncPrintf(" CENTER X>%3.3f Y>%3.3f Z>%3.3f \n", Center.x, Center.y, Center.z);
            osSyncPrintf(" ROT    X>%3.3f Y>%3.3f Z>%3.3f \n", CRot.x, CRot.y, CRot.z);
            osSyncPrintf(" ZOOM   %3.3f \n\n", CZoom);
        }
        if (logJam_CameraDebugMode++ > 3) {
            logJam_CameraDebugMode = 0;
        }
    }
}

typedef struct LogJamCamSave {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 zoom;
    /* 0x1C */ f32 unused1C;
    /* 0x20 */ f32 unused20;
} LogJamCamSave; // sizeof 0x24

extern LogJamCamSave logJam_CameraSaved[];

void logJam_CameraApply(s32 camIndex);

// Move the camera toward its target.
void logJam_CameraUpdate(void) {
    f32 t;

    if (logJam_CameraTime <= 0) {
        logJam_CameraApply(0);
        logJam_CameraMoving = 0;
        return;
    }
    if (logJam_CameraTimeLeft == 0) {
        Center.x = logJam_CameraSaved[0].center.x;
        Center.y = logJam_CameraSaved[0].center.y;
        Center.z = logJam_CameraSaved[0].center.z;
        CRot.x = logJam_CameraSaved[0].rot.x;
        CRot.y = logJam_CameraSaved[0].rot.y;
        CRot.z = logJam_CameraSaved[0].rot.z;
        CZoom = logJam_CameraSaved[0].zoom;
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
        logJam_CameraTime = 0;
    } else {
        t = (f32)logJam_CameraTimeLeft / (f32)logJam_CameraTime;
        Center.x = logJam_Lerp(t, logJam_CameraSaved[0].center.x, logJam_CameraSaved[1].center.x);
        Center.y = logJam_Lerp(t, logJam_CameraSaved[0].center.y, logJam_CameraSaved[1].center.y);
        Center.z = logJam_Lerp(t, logJam_CameraSaved[0].center.z, logJam_CameraSaved[1].center.z);
        CRot.x = logJam_AngleLerp(t, logJam_CameraSaved[0].rot.x, logJam_CameraSaved[1].rot.x);
        CRot.y = logJam_AngleLerp(t, logJam_CameraSaved[0].rot.y, logJam_CameraSaved[1].rot.y);
        CRot.z = logJam_AngleLerp(t, logJam_CameraSaved[0].rot.z, logJam_CameraSaved[1].rot.z);
        CZoom = logJam_Lerp(t, logJam_CameraSaved[0].zoom, logJam_CameraSaved[1].zoom);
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
        if (logJam_CameraTimeLeft > 0) {
            logJam_CameraTimeLeft--;
        } else {
            logJam_CameraTimeLeft++;
        }
    }
    logJam_CameraMoving = 1;
    logJam_CameraApply(0);
}

// Save the current camera in a slot.
void logJam_CameraSave(s32 index) {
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
    logJam_CameraSaved[index].center.x = Center.x;
    logJam_CameraSaved[index].center.y = Center.y;
    logJam_CameraSaved[index].center.z = Center.z;
    logJam_CameraSaved[index].rot.x = CRot.x;
    logJam_CameraSaved[index].rot.y = CRot.y;
    logJam_CameraSaved[index].rot.z = CRot.z;
    logJam_CameraSaved[index].zoom = CZoom;
    logJam_CameraSaved[index].unused1C = logJam_CameraSaved[index].unused20 = 0.0f;
}

// Start moving the camera to a new view over a number of frames.
void logJam_CameraMoveTo(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 zoom, s32 time) {
    if (time > 0) {
        logJam_CameraTimeLeft = time - 1;
        logJam_CameraTime = time;
        if (x != 65535.0f) {
            logJam_CameraSaved[0].center.x = x;
        } else {
            logJam_CameraSaved[0].center.x = Center.x;
        }
        if (y != 65535.0f) {
            logJam_CameraSaved[0].center.y = y;
        } else {
            logJam_CameraSaved[0].center.y = Center.y;
        }
        if (z != 65535.0f) {
            logJam_CameraSaved[0].center.z = z;
        } else {
            logJam_CameraSaved[0].center.z = Center.z;
        }
        if (rx != 65535.0f) {
            logJam_CameraSaved[0].rot.x = rx;
        } else {
            logJam_CameraSaved[0].rot.x = CRot.x;
        }
        if (ry != 65535.0f) {
            logJam_CameraSaved[0].rot.y = ry;
        } else {
            logJam_CameraSaved[0].rot.y = CRot.y;
        }
        if (rz != 65535.0f) {
            logJam_CameraSaved[0].rot.z = rz;
        } else {
            logJam_CameraSaved[0].rot.z = CRot.z;
        }
        if (zoom != 65535.0f) {
            logJam_CameraSaved[0].zoom = zoom;
        } else {
            logJam_CameraSaved[0].zoom = CZoom;
        }
        logJam_CameraSave(1);
    }
}

// Set the camera from the center, angles and distance.
void logJam_CameraApply(s32 camIndex) {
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

// Signed difference of two angles in degrees.
f32 logJam_AngleDiff(f32 a, f32 b) {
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

double fmod(double, double);

// Turn one angle toward another by a step.
f32 logJam_AngleApproach(f32 goal, f32 value, f32 maxStep) {
    f32 diff;
    f32 change;

    if (goal >= 360.0) {
        goal -= 360.0;
    } else if (goal < 0.0) {
        goal += 360.0;
    }
    if (value >= 360.0) {
        value -= 360.0;
    } else if (value < 0.0) {
        value += 360.0;
    }
    diff = fmod(goal - value + 360.0, 360.0);
    if (diff < 180.0) {
        if (diff <= maxStep) {
            change = diff;
        } else {
            change = maxStep;
        }
    } else if (360.0 - diff <= maxStep) {
        change = -(360.0 - diff);
    } else {
        change = -maxStep;
    }
    change += value;
    if (change >= 360.0) {
        change -= 360.0;
    } else if (change < 0.0) {
        change += 360.0;
    }
    return change;
}

// Interpolate between two values.
f32 logJam_Lerp(f32 t, f32 from, f32 to) {
    return from + (t * (to - from));
}

// Interpolate between two angles.
f32 logJam_AngleLerp(f32 t, f32 from, f32 to) {
    return logJam_AngleApproach(to, from, __builtin_fabsf(logJam_AngleDiff(to, from) * t));
}

// Move a value toward a goal by a step. Within one step of the goal the goal is returned.
f32 logJam_Approach(f32 goal, f32 value, f32 step) {
    if (__builtin_fabs(goal - value) < step) {
        return goal;
    }
    if (goal < value) {
        step = -step;
    }
    return value + step;
}

// Store a 32 bit value in an object's work bytes.
void logJam_PtrSet(omObjData *obj, u32 value) {
    obj->work[0] = value >> 24;
    obj->work[1] = (value >> 16) & 0xFF;
    obj->work[2] = (value >> 8) & 0xFF;
    obj->work[3] = value & 0xFF;
}

// Read the value stored by logJam_PtrSet.
u32 logJam_PtrGet(omObjData *obj) {
    LogJamColor color;

    color.c.r = obj->work[0];
    color.c.g = obj->work[1];
    color.c.b = obj->work[2];
    color.c.a = obj->work[3];
    return color.rgba;
}

typedef struct LogJamMotionInfo {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 start;
    /* 0x04 */ char unk04[8];
} LogJamMotionInfo;

typedef struct LogJamObjData {
    /* 0x00 */ char unk00[0xE8];
    /* 0xE8 */ LogJamMotionInfo *motions;
} LogJamObjData;

// Blend to another motion.
void logJam_MotionShift(omObjData *obj, s16 motion, s32 blend) {
    HmfModel *model = &HmfModelData[obj->model[0]];
    LogJamMotionInfo *info;

    Hu3DMotionShiftSet(obj->model[0], obj->motion[motion], 0, blend, 0);
    info = &((LogJamObjData *)obj->data)->motions[motion];
    if (info->flags & 1) {
        model->nextMotionAttr = 2;
    } else {
        model->nextMotionAttr = 0;
    }
    model->nextMotionStart = info->start;
}

// Blend to another motion, starting at a given frame.
void logJam_MotionShiftAt(omObjData *obj, s16 motion, s16 frame) {
    HmfModel *model = &HmfModelData[obj->model[0]];

    logJam_MotionShift(obj, motion, 5);
    model->nextMotionTime = frame;
}

typedef struct LogJamKey {
    u16 flags;
    u16 start;
    char pad4[8];
} LogJamKey;
typedef struct LogJamMotWork {
    char pad[0xE8];
    LogJamKey *keys;
} LogJamMotWork;

// Switch motion at once, at a given frame.
void logJam_MotionSet(omObjData *obj, s16 index, s16 frame) {
    HmfModel *m = &HmfModelData[obj->model[0]];
    LogJamKey *key;

    m->motionNo = ((u8 *)&obj->motion[index])[1];
    m->motionSpeed = 1.0f;
    m->motionTime = 1.0f;
    m->motionStart = 1.0f;
    m->nextMotionNo = 0xFF;
    m->motionTime = frame;
    key = &((LogJamMotWork *)obj->data)->keys[index];
    if (key->flags & 1) {
        m->motionAttr = 2;
    } else {
        m->motionAttr = 0;
    }
    m->motionStart = key->start;
}

// Freeze the current motion.
void logJam_MotionStop(omObjData *obj) {
    HmfModel *model = &HmfModelData[obj->model[0]];

    model->motionSpeed = 0.0f;
}

extern s8 HmfPauseF;

// Finish a motion blend when its time is up.
void logJam_MotionShiftCheck(omObjData *obj) {
    f32 frame = 0.0f;
    HmfModel *m = &HmfModelData[obj->model[0]];

    if (m->nextMotionNo != 0xFF) {
        if (HmfPauseF == 0) {
            frame = m->blendTime + 2;
        }
        if (m->blendLength <= frame) {
            m->motionNo = m->nextMotionNo;
            m->motionTime = m->nextMotionTime;
            m->motionAttr = m->nextMotionAttr;
            m->motionStart = m->nextMotionStart;
            m->nextMotionNo = 0xFF;
            m->motionSpeed = 1.0f;
        }
    }
}

// Update the player's seventh model through the shared minigame code.
void logJam_ShadowUpdate(omObjData *obj) {
    if (obj->model[6] != -1) {
        MgModelMotionRewind(obj->model[6]);
    }
}

extern void *Hu3DMtxBakeBuf;
extern void *Hu3DMtxBakeIdx;
extern s16 Hu3DMtxBakeNum;
extern f32 Hu3DMtxStack[][4][4];
extern s16 Hu3DMtxStackNo;
s32 Hu3DObjIndexGet(HmfData *, s32);
void Hu3DMotionExec(HmfData *, f32, D_800CCF58_main_Struct *, s32);
void Hu3DMotionBlendExec(HmfData *, f32, f32);
void Hu3DNodeMtxWalk(HmfData *, s16, s16);

// Matrix of a named attachment point on a model.
void logJam_HookMtxGet(s16 index, s32 nodeName, Mtx *mtx) {
    HmfModel *model = &HmfModelData[index];
    HmfData *hmf = model->hmf;
    s32 idx = Hu3DObjIndexGet(hmf, nodeName);
    D_800CCF58_main_Struct *s = &Hu3DMotionData[HmfModelData[index].motionNo];
    s16 buf[4];

    Hu3DMtxBakeBuf = mtx;
    Hu3DMtxBakeIdx = buf;
    Hu3DMtxBakeNum = 0;
    if (model->layerMotionNo != 0xFF) {
        hmf->unk94 = (void *)&Hu3DMotionData[model->layerMotionNo];
        hmf->unkAC = model->layerMotionTime;
    } else {
        hmf->unk94 = NULL;
    }
    if (model->nextMotionNo != 0xFF && model->blendLength != 0) {
        hmf->unk90 = (void *)&Hu3DMotionData[model->nextMotionNo];
        hmf->unkA4 = model->nextMotionTime;
        hmf->unkA8 = (f32)model->blendTime / (f32)model->blendLength;
    } else {
        hmf->unk90 = NULL;
    }
    guMtxIdentF(Hu3DMtxStack[0]);
    Hu3DMotionExec(hmf, model->motionTime, s, 1);
    if (hmf->unk90 != NULL) {
        Hu3DMotionBlendExec(hmf, hmf->unkA4, hmf->unkA8);
    }
    if (hmf->unk94 != NULL) {
        Hu3DMotionExec(hmf, hmf->unkAC, (D_800CCF58_main_Struct *)hmf->unk94, 0);
    }
    Hu3DMtxStackNo = 0;
    Hu3DNodeMtxWalk(hmf, 0, idx);
    if (Hu3DMtxBakeNum >= 2) {
        osSyncPrintf("Mtx Made Over\n");
    }
}

void Hu3DMtxScaleApply(Mtx *, f32, f32, f32);
void Hu3DMtxCat(Mtx *, Mtx *, s32);
void logJam_HookMtxGet(s16 index, s32 nodeName, Mtx *mtx);

// Matrix of an attachment point in world space.
void logJam_HookWorldMtxGet(omObjData *obj, s32 nodeName, s32 out) {
    Mtx worldMtx;
    Mtx hookMtx;

    HuMtxIdentF(&worldMtx);
    Hu3DMtxTransApply(&worldMtx, obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DMtxRotApply(&worldMtx, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DMtxScaleApply(&worldMtx, obj->scale.x, obj->scale.y, obj->scale.z);
    logJam_HookMtxGet(obj->model[0], nodeName, &hookMtx);
    Hu3DMtxCat(&hookMtx, &worldMtx, out);
}

// Make a model that shows a sprite animation.
s32 logJam_SprModelCreate(HuSprite_Unk84_Struct *image, RGBA *color) {
    HmfData *hmf;
    Gfx *start;
    Gfx *gfx;
    s32 size;
    s32 model;
    s32 fmt;
    s32 i;

    start = gfx = HuMemAlloc(0x10000);
    model = Hu3DDisplayListModelCreate(0x8C1, start, 4);
    hmf = HmfModelData[model].hmf;
    hmf->unk60->unk50 |= 0x01010000;
    HuMemFree(hmf->unk3C);
    hmf->unk3C = HuMemAllocTag(0x18, Hu3DMallocTag);
    logJam_SprModelGfxBuild(image, hmf, 1.0f, 0, 0);
    gSPDisplayList(gfx++, osVirtualToPhysical(logJam_SprGfxSetup));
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
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_NOOP2);
    if (image->pixelBits & 0x8000) {
        gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
    } else {
        gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    }
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    hmf->unk3C->unk10 = HuMemAllocTag(size, hmf->unk0E);
    bcopy(start, hmf->unk3C->unk10, size);
    HuMemFree(start);
    start = gfx = HuMemAlloc(0x10000);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    if (image->palColorNum >= 2) {
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        if (image->pixelBits == 4) {
            gDPLoadTLUT_pal16(gfx++, 0, image->palette);
        } else {
            gDPLoadTLUT_pal256(gfx++, image->palette);
        }
        gDPPipeSync(gfx++);
        fmt = 2;
    } else {
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        gDPPipeSync(gfx++);
        fmt = (image->pixelBits & 0x8000) ? 4 : 0;
    }
    switch (image->pixelBits & 0xFFF) {
        case 4:
            gDPLoadTextureBlock_4b(gfx++, 0x02000000, fmt,
                                   image->images->width, image->images->height, 0,
                                   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 8:
            gDPLoadTextureBlock(gfx++, 0x02000000, fmt, G_IM_SIZ_8b,
                                image->images->width, image->images->height, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 16:
            gDPLoadTextureBlock(gfx++, 0x02000000, fmt, G_IM_SIZ_16b,
                                image->images->width, image->images->height, 0,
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
    size = (u32)gfx - (u32)start;
    hmf->unk3C->unk14 = HuMemAllocTag(size, hmf->unk0E);
    bcopy(start, hmf->unk3C->unk14, size);
    HuMemFree(start);
    for (i = 0; i < Hu3DBufNum; i++) {
        gfx = hmf->unk3C->unk00[i + 1] = HuMemAllocTag(0x100, hmf->unk0E);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x02, osVirtualToPhysical(image->images->pixels));
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->unk3C->unk10));
        gDPSetPrimColor(gfx++, 0, 0, color->r, color->g, color->b, color->a);
        gDPPipeSync(gfx++);
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->unk3C->unk14));
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
    hmf->unk3C->unk00[0] = hmf->unk3C->unk00[Hu3DBufNo + 1];
    return model;
}

// Make another sprite model that shares the first one's images.
s32 logJam_SprModelCopy(HuSprite_Unk84_Struct *image, u16 srcModel, RGBA *color) {
    HmfModel *model = &HmfModelData[srcModel];
    HmfData *src = model->hmf;
    HmfData *dst;
    Gfx *gfx;
    s32 id;
    s32 i;

    id = Hu3DDisplayListModelCreate(model->attr, NULL, 4);
    dst = HmfModelData[id].hmf;
    dst->unk60->unk50 = src->unk60->unk50;
    HuMemFree(dst->unk3C);
    dst->unk3C = HuMemAllocTag(0x18, Hu3DMallocTag);
    dst->unk3C->unk10 = src->unk3C->unk10;
    dst->unk3C->unk14 = src->unk3C->unk14;
    for (i = 0; i < Hu3DBufNum; i++) {
        gfx = dst->unk3C->unk00[i + 1] = HuMemAllocTag(0x100, dst->unk0E);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x02, osVirtualToPhysical(image->images->pixels));
        gSPDisplayList(gfx++, osVirtualToPhysical(dst->unk3C->unk10));
        gDPSetPrimColor(gfx++, 0, 0, color->r, color->g, color->b, color->a);
        gDPPipeSync(gfx++);
        gSPDisplayList(gfx++, osVirtualToPhysical(dst->unk3C->unk14));
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
    dst->unk3C->unk00[0] = dst->unk3C->unk00[Hu3DBufNo + 1];
    return id;
}

// Show one frame of a sprite model.
void logJam_SprModelFrameSet(u16 modelId, HuSprite_Unk84_Struct *image, u16 frame, RGBA *color) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *hmf = model->hmf;
    HmfModelData_Unk64_Unk3C_Struct *buf = hmf->unk3C;
    Gfx *gfx = buf->unk00[Hu3DBufNo + 1];

    buf->unk00[0] = gfx;
    gDPPipeSync(&gfx[0]);
    gSPSegment(&gfx[1], 0x02, osVirtualToPhysical(image->images[frame].pixels));
    gSPDisplayList(&gfx[2], osVirtualToPhysical(hmf->unk3C->unk10));
    gDPSetPrimColor(&gfx[3], 0, 0, color->r, color->g, color->b, color->a);
    gDPPipeSync(&gfx[4]);
    gSPDisplayList(&gfx[5], osVirtualToPhysical(hmf->unk3C->unk14));
    gDPPipeSync(&gfx[6]);
    gSPEndDisplayList(&gfx[7]);
}

// Build the vertices for one sprite model frame. Returns how many strips the picture is cut into.
s32 logJam_SprModelGfxBuild(HuSprite_Unk84_Struct *image, HmfData *hmf, f32 scale, u16 offsetX, u16 offsetY) {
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
    s32 stripTexH;
    s32 stripH;
    s32 vtxCount;
    s32 i;
    s32 j;

    if (image->palColorNum >= 2) {
        tmemSize = 0x800;
    } else {
        tmemSize = 0x1000;
    }
    width = image->images->width;
    height = image->images->height;
    quadW = width * 100.0 * scale / 32.0;
    quadH = height * 100.0 * scale / 32.0;
    if ((image->pixelBits & 0xFFF) == 4) {
        bytes = ((width + 1) & 0xFFFE) * height * 4;
    } else {
        bytes = width * height * image->pixelBits;
    }
    bytes = (bytes < 0) ? (bytes + 7) : bytes;
    bytes >>= 3;
    strips = bytes / tmemSize;
    if (strips <= 0) {
        strips = 1;
    }
    stripTexH = height / strips;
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
        vtx[1].v.tc[1] = (stripTexH - 1) * 64;
        vtx[2].v.ob[0] = (s32) - (quadW * 0.5);
        vtx[2].v.ob[1] = (s32)(quadH * 0.5 - stripH * i);
        vtx[2].v.tc[0] = 0;
        vtx[2].v.tc[1] = 0;
        vtx[3].v.ob[0] = (s32) - (quadW * 0.5);
        vtx[3].v.ob[1] = (s32)(quadH * 0.5 - stripH * (i + 1));
        vtx[3].v.tc[0] = 0;
        vtx[3].v.tc[1] = (stripTexH - 1) * 64;
        for (j = 0; j < 4; j++) {
            vtx[j].v.ob[0] += offsetX;
            vtx[j].v.ob[1] += offsetY;
            vtx[j].v.ob[2] = 0;
            vtx[j].v.flag = 0;
            vtx[j].v.cn[3] = 0xFF;
            vtx[j].v.cn[0] = vtx[j].v.cn[1] = vtx[j].v.cn[2] = 0;
        }
    }
    vtx = vtxStart;
    for (i = 0; i < Hu3DBufNum; i++) {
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
