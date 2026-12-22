#include "common.h"
#include "logJam.h"

extern s16 D_800CDD6A_main;
extern u8 D_800D1FF0_main;
extern Gfx logJam_SprGfxSetup[];
s32 logJam_SprModelGfxBuild(HuSprite_Unk84_Struct *arg0, HmfData *arg1, f32 arg2, u16 arg3, u16 arg4);

extern UnkLogJam0C *logJam_Tally;

extern u8 D_800D2008_main;

void MgModelMotionRewind(u8);

f32 logJam_AngleApproach(f32, f32, f32);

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
extern u16 D_800EBE28_minigame;
extern omObjData *D_800EC1C0_minigame[];

extern s16 *logJam_LogModel;

u32 logJam_PtrGet(omObjData *);
void logJam_MotionShiftCheck(omObjData *);

extern LogJamEntry78 *logJam_Log;

void logJam_MotionShift(omObjData *, s16, s32);

extern s32 logJam_LogModelFile[];

extern omObjData *logJam_LogObj;
void logJam_LogKill(s16);

extern void *HuMemAllocTag(s32 size, s16 tag);

extern HmfModel *HmfModelData;

extern LogJamWork10 *logJam_SprData;

extern u16 D_800EC280_minigame;
extern s16 D_800EC1B8_minigame;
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
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    D_800EC1B8_minigame = 0;
    logJam_TimeLeft = 900;
    logJam_StateTime = 0;
    logJam_FrameNo = 0;
    logJam_State = -1;
    logJam_ResultTime = 0;
    logJam_Unused = -1;
    logJam_SprData = HuMemAllocTag(0x40, 0x7918);
    logJam_MainObj = omAddObj(0x20, 0, 0, -1, logJam_Start);
    memset(&logJam_FlowData, 0, sizeof(logJam_FlowData));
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

typedef struct LogJamMember {
    /* 0x00 */ char unk00[6];
    /* 0x06 */ s16 win;
    /* 0x08 */ char unk08[0x10];
    /* 0x18 */ s16 player;
    /* 0x1A */ char unk1A[2];
    /* 0x1C */ s16 name;
} LogJamMember;

typedef struct LogJamTeam {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ LogJamMember *a;
    /* 0x0C */ LogJamMember *b;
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
                    GMesCreate(0x1E, team1->a->name, team1->b->name);
                    GwPlayer[team1->a->player].bonusCoin += 10;
                    GwPlayer[team1->b->player].bonusCoin += 10;
                    team1->a->win = team1->b->win = 0;
                    team2->a->win = team2->b->win = 1;
                    HuAudSeqPlay(0x66);
                    logJam_ResultTime = 0x8C;
                } else if (team1->score < team2->score) {
                    GMesCreate(0x1E, team2->a->name, team2->b->name);
                    GwPlayer[team2->a->player].bonusCoin += 10;
                    GwPlayer[team2->b->player].bonusCoin += 10;
                    team1->a->win = team1->b->win = 1;
                    team2->a->win = team2->b->win = 0;
                    HuAudSeqPlay(0x66);
                    logJam_ResultTime = 0x8C;
                } else {
                    GMesCreate(0x20);
                    team1->a->win = team1->b->win = 1;
                    team2->a->win = team2->b->win = 1;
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
    } else if (D_800D530C_main == 1 && WipeStatGet() == 0) {
        logJam_QuitTimer = 16;
        WipeCreateOut(0, logJam_QuitFadeTime[0]);
        HuAudSeqFadeOut(logJam_QuitFadeTime[0]);
        HuAudFXFadeOutAll(logJam_QuitFadeTime[0]);
    }
}

extern LogJamPlayerWork *logJam_TeamWork;
extern s32 logJam_PlayerOrder[];
extern s16 logJam_DefaultTeams[][2][2];
extern s16 logJam_SlotRole[];
extern s16 logJam_SlotPriority[];
extern Vec logJam_PlayerPos[];
extern f32 logJam_PlayerRotY[];
extern omObjData *D_800EC598_minigame[];
void MgShadowTypeSet(s32);
void MgPhysicsInit(void);
void logJam_TeamUpdate(omObjData *obj);
void logJam_PlayerInit(omObjData *obj);
void logJam_PtrSet(omObjData *arg0, u32 color);

// Make the two teams from the players' groups and create the four players.
void logJam_PlayersCreate(void) {
    s32 team[2][2];
    LogJamPlayerWork *work;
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
        work->unk14 = 0;
        work->entry = -1;
        work->unk18 = -1;
        work->frame = 0;
        work->model = -1;
        work->unk1E = 0;
        work->timer = 0;
        work->pos.x = (work->pos.y = (work->pos.z = 0.0f));
        work->rotX = (work->rotY = (work->unk38 = 0.0f));
        work->velY = 0.0f;
        work->rotXVel = (work->rotYVel = 0.0f);
        logJam_TeamObj[i] = omAddObj(i + 16, 0, 0, -1, logJam_TeamUpdate);
        logJam_PtrSet(logJam_TeamObj[i], (u32) work);
        for (j = 0; j < 2; j++) {
            slot = &logJam_Slot[(i * 2) + j];
            slot->index = (i * 2) + j;
            slot->side = i;
            slot->type = logJam_SlotRole[slot->index];
            slot->player = team[i][j];
            D_800EC598_minigame[D_800EC280_minigame] = omAddObj(logJam_SlotPriority[slot->index], 8, 11, -1, logJam_PlayerInit);
            obj = D_800EC598_minigame[D_800EC280_minigame];
            D_800EC280_minigame++;
            obj->trans.x = logJam_PlayerPos[slot->index].x;
            obj->trans.z = logJam_PlayerPos[slot->index].z;
            obj->rot.y = logJam_PlayerRotY[slot->index];
            logJam_PtrSet(obj, (u32) slot);
            if (slot->type == 0) {
                (*work).unk00 = obj;
                work->unk08 = slot;
            } else {
                work->unk04 = obj;
                work->unk0C = slot;
            }
        }
    }
}

const Vec logJam_PuffScale = { 0.7f, 0.7f, 0.7f };

extern Vec logJam_StumpPos[];
extern const Vec logJam_PuffScale;
u8 MgFlowStateGet(void);
extern LogJamColor logJam_DustColor;
void logJam_TosserUpdate(omObjData *, LogJamPlayerWork *);
void logJam_ChopperUpdate(omObjData *, LogJamPlayerWork *);
LogJamEntry78 *logJam_LogGet(s16 index);
s32 logJam_PuffStart(Vec *pos, Vec *vel, Vec *scale, f32 speed, RGBA *color);
void logJam_TallySet(s16 arg0, s16 arg1);
f32 logJam_Approach(f32 current, f32 target, f32 step);
void HuMtxIdentF(Mtx *);
void Hu3DMtxRotApply(Mtx *, f32, f32, f32);

// Per-frame update of one team: both players, the tally and a dropped log.
void logJam_TeamUpdate(omObjData *obj) {
    Vec pos;
    Vec scale = logJam_PuffScale;
    LogJamPlayerWork *work;
    LogJamEntry78 *entry;
    s16 done = FALSE;

    work = (LogJamPlayerWork *)logJam_PtrGet(obj);
    logJam_TosserUpdate(work->unk00, work);
    logJam_ChopperUpdate(work->unk04, work);
    if (work->score >= 30) {
        work->score = 29;
    }
    logJam_TallySet(work->side, work->score);
    if (MgFlowStateGet() == 3 && work->entry != -1) {
        entry = logJam_LogGet(work->entry);
        pos.x = entry->pos.x;
        pos.z = entry->pos.z;
        pos.y = entry->pos.y + 40.0000005960464478;
        logJam_PuffStart(&pos, NULL, &scale, 1.0f, (RGBA *)&logJam_DustColor);
        logJam_LogKill(work->entry);
        work->entry = work->unk18 = -1;
    }
    if (work->model != -1) {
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
        Hu3DModelPosSet(work->model, work->pos.x, work->pos.y, work->pos.z);
        Hu3DModelRotSet(work->model, 0.0f, work->rotY, 0.0f);
        if (work->timer >= 0) {
            pos.x = work->pos.x;
            pos.z = work->pos.z;
            pos.y = work->pos.y - 50.0;
            logJam_PuffStart(&pos, NULL, &scale, 1.0f, (RGBA *)&logJam_DustColor);
            Hu3DModelAttrChange(work->model, 4, 4);
            done = TRUE;
        }
        HuMtxIdentF((Mtx *)HmfModelData[work->model].mtx);
        Hu3DMtxTransApply((Mtx *)HmfModelData[work->model].mtx, 0.0f, -50.0f, 0.0f);
        Hu3DMtxRotApply((Mtx *)HmfModelData[work->model].mtx, work->rotX, 0.0f, 0.0f);
        work->timer++;
        if (done) {
            work->model = -1;
        }
    }
    work->frame++;
}

const char logJam_HookName[] = "item_hook";

typedef struct LogJamPlayerSetup {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 side;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 state;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 anims;
    /* 0x18 */ s16 player;
    /* 0x1A */ s16 pad;
    /* 0x1C */ s16 chr;
    /* 0x1E */ s16 stat;
    /* 0x20 */ s16 level;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s16 timer;
    /* 0x2A */ s16 interval;
    /* 0x2C */ s16 buttons;
    /* 0x2E */ s16 streak;
    /* 0x30 */ s16 maxStreak;
    /* 0x32 */ s16 motion;
    /* 0x34 */ s16 unk34;
} LogJamPlayerSetup;

typedef struct LogJamMgObjData {
    /* 0x00 */ char unk00[0x50];
    /* 0x50 */ u16 flags;
    /* 0x52 */ char unk52[0x9A];
    /* 0xEC */ s32 unkEC;
} LogJamMgObjData;

extern s32 D_800A178C_main[][6];
extern s32 logJam_CharDir[];
extern s32 logJam_MotionFile[];
extern const char logJam_HookName[];
void MgPlayerCreate(omObjData *, u32, s32, u16, s32, s32);
void MgPlayerMotionRegisterData(omObjData *, u16, s32, s32, u16);
void Hu3DModelHookSet(s16, s16, char *);
s16 logJam_LogModelLink(s16 row, s16 col);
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
    work->stat = GwPlayer[player].stat & 1;
    work->level = GwPlayer[player].cpu_difficulty;
    model = D_800A178C_main[chr][0];
    motion = D_800A178C_main[chr][2];
    MgPlayerCreate(obj, model, motion, player, 0x6A9, 0x299);
    data = obj->data;
    data->flags &= ~1;
    data->unkEC = 0;
    if (work->side == 1) {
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
    if (work->side == 1) {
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
        work->anims = logJam_CharDir[chr] | 0x31;
    } else if (chr == 1 || chr == 6) {
        MgPlayerMotionRegisterData(obj, 9, HuCharDataIdGet(chr, logJam_MotionFile[0]), 1, 0x78);
        work->anims = logJam_CharDir[chr] | logJam_MotionFile[0];
    } else {
        k = rand8() & 1;
        MgPlayerMotionRegisterData(obj, 9, HuCharDataIdGet(chr, logJam_MotionFile[k]), 1, 0x78);
        work->anims = logJam_CharDir[chr] | logJam_MotionFile[k];
    }
    MgPlayerMotionRegisterData(obj, 0xA, HuCharDataIdGet(chr, logJam_MotionFile[2]), 1, 0x78);
    work->unk06 = -1;
    work->unk0C = 0;
    work->unk0A = 0;
    work->unk22 = -1;
    work->unk24 = -1;
    work->unk26 = -1;
    work->unk10 = 0;
    work->unk0E = 0;
    work->timer = 0;
    work->interval = 10;
    work->buttons = 0;
    work->streak = 0;
    work->maxStreak = 4 - work->level;
    if (work->side == 0) {
        work->state = 0;
        logJam_MotionShift(obj, 0, 5);
        work->motion = 0;
    } else {
        work->state = 5;
        logJam_MotionSet(obj, 4, 7);
        work->motion = 4;
    }
    work->unk34 = 0;
    obj->func = (omObjFunc)logJam_PlayerUpdate;
}

// Per-frame housekeeping of a player: shadow model and motion changes.
void logJam_PlayerUpdate(omObjData *obj) {
    LogJamWorkC *work = (LogJamWorkC *)logJam_PtrGet(obj);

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
            if (D_800EC598_minigame[i]->model[logJam_HeldModelNo[j]] != -1) {
                Hu3DModelKill(D_800EC598_minigame[i]->model[logJam_HeldModelNo[j]]);
                D_800EC598_minigame[i]->model[logJam_HeldModelNo[j]] = -1;
            }
        }
    }
}

typedef struct LogJamJumpWork {
    /* 0x00 */ s16 side;
    /* 0x02 */ char unk02[4];
    /* 0x06 */ s16 result;
    /* 0x08 */ s16 state;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 timer;
    /* 0x0E */ s16 duration;
    /* 0x10 */ f32 velY;
    /* 0x14 */ u32 unk14;
    /* 0x18 */ s16 player;
    /* 0x1A */ s16 pad;
    /* 0x1C */ s16 chr;
    /* 0x1E */ s16 isCpu;
    /* 0x20 */ char unk20[2];
    /* 0x22 */ s16 entry;
    /* 0x24 */ s16 button;
    /* 0x26 */ s16 pressed;
} LogJamJumpWork;

typedef struct LogJamJumpCtx {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ s32 mode;
} LogJamJumpCtx;

extern Vec logJam_ResultPos[];
extern s32 logJam_WinVoice[];
extern s32 logJam_LoseVoice[];
void logJam_ComChopperInput(omObjData *obj, LogJamCpuCtx *ctx);
s16 logJam_AirFramesGet(f32 speed, f32 decel);
s16 logJam_LogCreate(s16 row, s16 col);
void logJam_LogPosSet(s16 index, f32 x, f32 y, f32 z);
void logJam_LogRotSet(s16 index, f32 xz, f32 y, f32 z);
void logJam_LogSplit(s16 index);
f32 logJam_Lerp(f32 arg0, f32 arg1, f32 arg2);
void logJam_MotionShiftAt(omObjData *obj, s16 motion, s16 value);
void logJam_MotionStop(omObjData *obj);
void logJam_HookWorldMtxGet(omObjData *obj, s32 arg1, s32 arg2);
void MgPlayerEffectPlay(omObjData *, s32, f32, f32, f32, f32, s32);

extern Vec logJam_TossPos[];
extern f32 logJam_CharHeight[];
void logJam_ComTosserInput(omObjData *obj, LogJamCpuCtx *ctx);
f32 logJam_AngleLerp(f32 a, f32 b, f32 c);
s32 logJam_MissFxStart(Vec *pos, Vec *vel, Vec *scale, f32 speed, RGBA *color);

// State machine of the player who tosses logs.
void logJam_TosserUpdate(omObjData *obj, LogJamPlayerWork *pw) {
    f32 mtx[4][4];
    Vec scale = logJam_PuffScale;
    Vec pos;
    f32 t = 0.0f;
    LogJamJumpWork *work = (LogJamJumpWork *)logJam_PtrGet(obj);
    HmfModel *model = &HmfModelData[obj->model[0]];
    LogJamJumpWork *partner = pw->unk0C;
    s32 pressed;

    if (work->isCpu != 0) {
        logJam_ComTosserInput(obj, (LogJamCpuCtx *)pw);
    }
    if (MgFlowStateGet() == 3 && work->state < 13) {
        work->state = 13;
        work->timer = 0;
    }
    if (*(s32 *)&work->state != 0x10000 && work->state < 13) {
        obj->rot.y = logJam_AngleApproach(logJam_PlayerRotY[work->side], obj->rot.y, 10.0f);
    }
    switch (work->state) {
        case 0:
            if (work->timer >= 3.0f && MgFlowStateGet() == 2) {
                logJam_MotionShift(obj, 7, 5);
                HuAudFXPlayPlayerChecked(0x38A, work->player);
                work->state = 1;
                work->unk0A = 0;
                work->timer = 0;
            }
            break;
        case 1:
            if (work->unk0A == 0) {
                t = work->timer / 14.0f;
                if (t < 0.0f) {
                    t = 0.0f;
                } else if (t > 1.0f) {
                    t = 1.0f;
                }
                obj->rot.y = logJam_AngleLerp(logJam_PlayerRotY[work->side], 0.0f, t);
                if (model->unk04 == 0xFF && model->unk40 >= 14.0f && model->unk02 == obj->motion[7]) {
                    work->button = (u8)(rand8() % 3);
                    Hu3DModelAttrChange(obj->model[work->button + 3], 4, 0);
                    work->unk0A++;
                    work->timer = 0;
                }
            } else {
                if (model->unk04 == 0xFF && model->unk40 >= 29.0f && model->unk02 == obj->motion[7]) {
                    work->state = 2;
                    work->unk0A = 0;
                    work->timer = 0;
                }
            }
            break;
        case 2:
            if ((D_800D5558_main[work->pad] & 0xE000) && pw->entry == -1 && partner->entry == -1 && (partner->state == 6 || partner->state == 7)) {
                switch (D_800D5558_main[work->pad]) {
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
                    model->unk40 = 0.0f;
                    model->unk44 = 0.0f;
                    omVibrate(work->player, 2, 3, 10);
                    work->state = 4;
                }
                work->unk0A = 0;
                work->timer = 0;
            }
            break;
        case 4:
            if (work->unk0A == 0) {
                model->unk40 += 2.0f;
                if (model->unk40 >= 10.0f) {
                    pos.x = obj->trans.x;
                    pos.y = obj->trans.y + logJam_CharHeight[work->chr];
                    pos.z = obj->trans.z;
                    logJam_MissFxStart(&pos, NULL, NULL, 1.0f, NULL);
                    work->unk0A++;
                }
            } else if (!(work->unk0A & 1)) {
                model->unk40 += 2.0f;
                if (model->unk40 >= 6.0f) {
                    work->unk0A++;
                }
            } else {
                model->unk40 -= 2.0f;
                if (model->unk40 <= 0.0f) {
                    if (work->unk0A == 1 || work->unk0A == 5 || work->unk0A == 9) {
                        pos.x = obj->trans.x;
                        pos.y = obj->trans.y + logJam_CharHeight[work->chr];
                        pos.z = obj->trans.z;
                        logJam_MissFxStart(&pos, NULL, NULL, 1.0f, NULL);
                    }
                    work->unk0A++;
                }
            }
            if (work->unk0A >= 9) {
                logJam_MotionStop(obj);
                model->unk40 = 0.0f;
                work->state = 2;
                work->unk0A = 0;
                work->timer = 0;
            }
            break;
        case 3:
            if (work->unk0A == 0) {
                if (model->unk04 == 0xFF && model->unk02 == obj->motion[8]) {
                    t = model->unk40 / 20.0f;
                }
                if (t < 0.0f) {
                    t = 0.0f;
                } else if (t > 1.0f) {
                    t = 1.0f;
                }
                obj->trans.x = logJam_Lerp(t, logJam_PlayerPos[work->side].x, logJam_TossPos[work->side].x);
                obj->trans.z = logJam_Lerp(t, logJam_PlayerPos[work->side].z, logJam_TossPos[work->side].z);
                if (model->unk04 == 0xFF && model->unk40 >= 19.0f && model->unk02 == obj->motion[8]) {
                    Hu3DModelAttrChange(obj->model[work->button + 3], 4, 4);
                    work->entry = logJam_LogCreate(work->button, 0);
                    logJam_LogPosSet(work->entry, logJam_StumpPos[pw->side].x, logJam_StumpPos[pw->side].y, logJam_StumpPos[pw->side].z);
                    logJam_LogRotSet(work->entry, 0.0f, 0.0f, 0.0f);
                    pw->entry = work->entry;
                    pw->unk18 = work->button;
                    pw->frame = 0;
                    work->button = -1;
                    work->entry = -1;
                    omVibrate(work->player, 10, 0, 10);
                    work->unk0A++;
                    work->timer = 0;
                }
            } else {
                if (model->unk04 == 0xFF && model->unk02 == obj->motion[8]) {
                    t = (model->unk40 - 19.0f) / 20.0f;
                }
                if (t < 0.0f) {
                    t = 0.0f;
                } else if (t > 1.0f) {
                    t = 1.0f;
                }
                obj->trans.x = logJam_Lerp(t, logJam_TossPos[work->side].x, logJam_PlayerPos[work->side].x);
                obj->trans.z = logJam_Lerp(t, logJam_TossPos[work->side].z, logJam_PlayerPos[work->side].z);
                if (model->unk04 == 0xFF && model->unk40 >= 39.0f && model->unk02 == obj->motion[8]) {
                    logJam_MotionShift(obj, 0, 5);
                    work->state = 0;
                    work->unk0A = 0;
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
                work->entry = -1;
            }
            logJam_MotionShift(obj, 0, 5);
            work->state = 14;
        case 14:
            obj->rot.y = logJam_AngleApproach(0.0f, obj->rot.y, 10.0f);
            obj->trans.x = logJam_Approach(logJam_PlayerPos[work->side].x, obj->trans.x, 10.0f);
            obj->trans.z = logJam_Approach(logJam_PlayerPos[work->side].z, obj->trans.z, 10.0f);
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
            obj->trans.x = logJam_Lerp(t, logJam_PlayerPos[work->side].x, logJam_ResultPos[work->side].x);
            obj->trans.z = logJam_Lerp(t, logJam_PlayerPos[work->side].z, logJam_ResultPos[work->side].z);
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
                        CharVoicePlayPanPlayer(work->unk14, -1, work->player);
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
void logJam_ChopperUpdate(omObjData *obj, LogJamPlayerWork *pw) {
    f32 mtx[4][4];
    Vec scale = logJam_PuffScale;
    LogJamJumpWork *work = (LogJamJumpWork *)logJam_PtrGet(obj);
    HmfModel *model = &HmfModelData[obj->model[0]];
    LogJamJumpCtx *ctx = pw->unk08;
    s32 button;
    f32 t;
    f32 endFrame;

    if (work->isCpu != 0) {
        logJam_ComChopperInput(obj, (LogJamCpuCtx *)pw);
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
                work->unk0A = 0;
                work->timer = 0;
            }
            break;
        case 6:
            if (model->unk04 == 0xFF && model->unk40 >= 19.0f && model->unk02 == obj->motion[3]) {
                work->state = 7;
                work->unk0A = 0;
                work->timer = 0;
            }
            break;
        case 7:
            if ((D_800D5558_main[work->pad] & 0xE000) && ctx->mode != 0x30000) {
                if (D_800D5558_main[work->pad] == 0x8000) {
                    work->pressed = 0;
                } else if (D_800D5558_main[work->pad] == 0x4000) {
                    work->pressed = 1;
                } else if (D_800D5558_main[work->pad] == 0x2000) {
                    work->pressed = 2;
                } else {
                    work->pressed = 3;
                }
                if (work->entry == 0x20) {
                    button = work->button;
                } else {
                    button = pw->unk18;
                }
                HuAudFXPlayPlayerChecked(0x38D, work->player);
                if (button == -1 || button == work->pressed) {
                    logJam_MotionShift(obj, 4, 2);
                    work->state = 8;
                } else {
                    logJam_MotionShift(obj, 5, 2);
                    work->state = 9;
                }
                work->unk0A = 0;
                work->timer = 0;
            }
            break;
        case 8:
            if (work->entry == 0x20) {
                button = work->button;
            } else {
                button = pw->unk18;
            }
            endFrame = 9.0f;
            if (model->unk04 == 0xFF && model->unk40 >= endFrame && model->unk02 == obj->motion[4]) {
                if (button == -1) {
                    HuAudFXPlayPlayerChecked(0x38C, work->player);
                    work->state = 12;
                    work->unk0A = 0;
                    work->timer = 0;
                    logJam_MotionShift(obj, 6, 5);
                    MgPlayerEffectPlay(obj, 6, logJam_StumpPos[pw->side].x, logJam_StumpPos[pw->side].y, logJam_StumpPos[pw->side].z, 0.0f, 0);
                } else {
                    HuAudFXPlayPlayerChecked(0x38B, work->player);
                    omVibrate(work->player, 10, 0, 10);
                    work->state = 10;
                    work->unk0A = 0;
                    work->timer = 0;
                    if (pw->entry != -1) {
                        work->entry = pw->entry;
                        pw->unk18 = -1;
                        pw->entry = -1;
                        pw->frame = 0;
                    } else {
                        Hu3DModelAttrChange(obj->model[work->button + 3], 4, 4);
                        work->entry = -1;
                        work->button = -1;
                        work->entry = logJam_LogCreate(button, 0);
                        logJam_LogPosSet(work->entry, logJam_StumpPos[pw->side].x, logJam_StumpPos[pw->side].y, logJam_StumpPos[pw->side].z);
                        logJam_LogRotSet(work->entry, 0.0f, 0.0f, 0.0f);
                    }
                    if (work->entry != -1) {
                        logJam_LogSplit(work->entry);
                        work->button = -1;
                        work->entry = -1;
                    }
                    if (MgFlowStateGet() == 2) {
                        pw->score++;
                    }
                }
            }
            break;
        case 9:
            if (model->unk04 == 0xFF && model->unk40 >= 8.0f && model->unk02 == obj->motion[5]) {
                HuAudFXPlayPlayerChecked(0x38C, work->player);
                work->state = 11;
                work->unk0A = 0;
                work->timer = 0;
                if (pw->entry != -1) {
                    work->entry = 0x20;
                    work->button = pw->unk18;
                    Hu3DModelAttrChange(obj->model[work->button + 3], 4, 0);
                    logJam_LogKill(pw->entry);
                    pw->unk18 = -1;
                    pw->entry = -1;
                    pw->frame = 0;
                    MgPlayerEffectPlay(obj, 6, logJam_StumpPos[pw->side].x, logJam_StumpPos[pw->side].y + 50.0, logJam_StumpPos[pw->side].z, 0.0f, 0);
                } else {
                    MgPlayerEffectPlay(obj, 6, logJam_StumpPos[pw->side].x, logJam_StumpPos[pw->side].y, logJam_StumpPos[pw->side].z, 0.0f, 0);
                }
                omVibrate(work->player, 2, 2, 20);
                logJam_MotionStop(obj);
            }
            break;
        case 10:
            if (work->timer >= 9.0f) {
                work->state = 5;
                work->unk0A = 0;
                work->timer = 0;
                logJam_MotionShift(obj, 3, 5);
            }
            break;
        case 11:
            if (work->timer >= 15.0f) {
                work->state = 6;
                work->unk0A = 0;
                work->timer = 0;
                logJam_MotionShiftAt(obj, 3, 12);
            }
            break;
        case 12:
            if (work->timer >= 90.0f) {
                logJam_MotionShift(obj, 3, 7);
                work->state = 5;
                work->unk0A = 0;
                work->timer = 0;
            }
            break;
        case 13:
            logJam_HookWorldMtxGet(obj, (s32)logJam_HookName, (s32)mtx);
            pw->model = obj->model[2];
            if (pw->model != -1) {
                HuMtxIdentF((Mtx *)HmfModelData[pw->model].mtx);
                Hu3DMtxTransApply((Mtx *)HmfModelData[pw->model].mtx, 0.0f, -50.0f, 0.0f);
                Hu3DModelAttrChange(pw->model, 0x4000, 0);
                pw->timer = 0;
                pw->pos.x = mtx[3][0];
                pw->pos.z = mtx[3][2];
                pw->pos.y = mtx[3][1] + 50.0;
                pw->velY = 30.000002f;
                pw->rotXVel = (u8)(rand8() % 10) + 40;
                pw->rotYVel = 3 - (u8)(rand8() % 6);
            }
            if (work->button != -1) {
                Hu3DModelAttrChange(obj->model[work->button + 3], 4, 4);
                logJam_PuffStart((Vec *)mtx[3], NULL, &scale, 1.0f, (RGBA *)&logJam_DustColor);
                work->button = -1;
                work->entry = -1;
            }
            logJam_MotionShift(obj, 0, 5);
            work->state = 14;
        case 14:
            obj->rot.y = logJam_AngleApproach(0.0f, obj->rot.y, 10.0f);
            obj->trans.x = logJam_Approach(logJam_PlayerPos[work->side].x, obj->trans.x, 10.0f);
            obj->trans.z = logJam_Approach(logJam_PlayerPos[work->side].z, obj->trans.z, 10.0f);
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
            obj->trans.x = logJam_Lerp(t, logJam_PlayerPos[work->side].x, logJam_ResultPos[work->side].x);
            obj->trans.z = logJam_Lerp(t, logJam_PlayerPos[work->side].z, logJam_ResultPos[work->side].z);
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
                        CharVoicePlayPanPlayer(work->unk14, -1, work->player);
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
void logJam_ComTosserInput(omObjData *obj, LogJamCpuCtx *ctx) {
    LogJamCpuWork *work = (LogJamCpuWork *)logJam_PtrGet(obj);
    LogJamCpuParams *params = ctx->params2;

    D_800D5558_main[work->pad] = 0;
    switch (work->state) {
        case 2:
            if (work->buttons) {
                D_800D5558_main[work->pad] |= work->buttons;
                break;
            }
            if (work->timer > work->interval) {
                if ((u8)(rand8() % 100) < work->level * 13 + 50 || work->streak >= work->maxStreak || params->mode == 0) {
                    switch ((s16)work->button) {
                        case 0:
                            work->buttons |= 0x8000;
                            break;
                        case 1:
                            work->buttons |= 0x4000;
                            break;
                        default:
                            work->buttons |= 0x2000;
                            break;
                    }
                    work->streak = 0;
                } else {
                    switch ((s16)work->button) {
                        case 0:
                            work->buttons |= 0x2000;
                            break;
                        case 1:
                            work->buttons |= 0x8000;
                            break;
                        default:
                            work->buttons |= 0x4000;
                            break;
                    }
                    work->streak++;
                }
                work->timer = 0;
                work->interval = (u8)(rand8() % 3) + (6 - work->level * 2) * 2;
            }
            break;
        case 1:
        case 3:
        case 4:
            work->buttons = 0;
            break;
    }
    work->timer++;
}

// Computer chopper: press the matching button, sometimes a wrong one.
void logJam_ComChopperInput(omObjData *obj, LogJamCpuCtx *ctx) {
    LogJamCpuWork *work = (LogJamCpuWork *)logJam_PtrGet(obj);
    LogJamCpuParams *params = ctx->params;
    s16 button;

    D_800D5558_main[work->pad] = 0;
    if (ctx->forced != -1) {
        button = ctx->forcedButton;
    } else {
        button = work->button;
    }
    switch (work->state) {
        case 7:
            if (work->buttons & 0xE000) {
                D_800D5558_main[work->pad] |= work->buttons;
                break;
            }
            if ((work->timer > work->interval) & (button != -1)) {
                if ((u8)(rand8() % 100) < work->level * 13 + 50 || work->streak >= work->maxStreak || params->mode == 0) {
                    switch (button) {
                        case 0:
                            work->buttons |= 0x8000;
                            break;
                        case 1:
                            work->buttons |= 0x4000;
                            break;
                        default:
                            work->buttons |= 0x2000;
                            break;
                    }
                    work->streak = 0;
                } else {
                    switch (button) {
                        case 0:
                            work->buttons |= 0x2000;
                            break;
                        case 1:
                            work->buttons |= 0x8000;
                            break;
                        default:
                            work->buttons |= 0x4000;
                            break;
                    }
                    work->streak++;
                }
                work->timer = 0;
                work->interval = (u8)(rand8() % 10) + 16 - work->level * 2;
            }
            break;
        case 8:
        case 9:
            work->buttons = 0;
            break;
    }
    work->timer++;
}

// TRUE when all four players are in the given state.
s16 logJam_PlayersAllState(s16 value) {
    s32 i;
    LogJamSlot *slot;

    for (i = 0, slot = logJam_Slot; i < 4; i++, slot++) {
        if (slot->unk08 != value) {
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
    LogJamEntry78 *entry;
    s32 i;

    entry = logJam_Log = HuMemAllocTag(32 * sizeof(LogJamEntry78), 0x7918);
    for (i = 0; i < 32; i++, entry++) {
        entry->id = i;
        entry->model[0] = -1;
        entry->model[1] = -1;
        entry->model[2] = -1;
        entry->active = 0;
        entry->row = 0;
        entry->unk0C = 0;
        entry->unk0E = 0;
        entry->pos.x = entry->pos.y = entry->pos.z = 0.0f;
        entry->scale.x = entry->scale.y = entry->scale.z = 0.0f;
        entry->unk28.x = entry->unk28.y = entry->unk28.z = 0.0f;
        memset(&entry->unk34, 0, sizeof(entry->unk34));
        memset(&entry->unk54, 0, sizeof(entry->unk54));
        entry->unk74 = 0;
    }
    logJam_LogObj = omAddObj(0x18, 0, 0, -1, logJam_LogUpdate);
    omSetStatBit(logJam_LogObj, 0xA0);
}

extern u8 D_800D6A90_main;

// Update every log in use, flashing those about to disappear.
void logJam_LogUpdate(omObjData *obj) {
    LogJamEntry78 *entry;
    s32 i;
    s32 j;

    for (i = 0, entry = logJam_Log; i < 32; i++, entry++) {
        if (entry->active == 0) {
            continue;
        }
        switch (entry->unk0C) {
            case 0:
                break;
            case 1:
                if ((entry->unk0E & 1) || omPauseChk() + D_800D6A90_main != 0) {
                    for (j = 0; j < 3; j++) {
                        if (entry->model[j] != -1) {
                            Hu3DModelAttrChange(entry->model[j], 4, 0);
                        }
                    }
                } else {
                    for (j = 0; j < 3; j++) {
                        if (entry->model[j] != -1) {
                            Hu3DModelAttrChange(entry->model[j], 4, 4);
                        }
                    }
                }
                if (entry->unk0E >= 30.0f) {
                    entry->unk0E = 0;
                    entry->unk0C++;
                }
                break;
            default:
                logJam_LogKill(entry->id);
                continue;
        }
        if (entry->unk74 != NULL && omPauseChk() + D_800D6A90_main == 0) {
            entry->unk74(entry);
        }
        if (entry->active == 0) {
            continue;
        }
        if (entry->model[0] != -1) {
            Hu3DModelPosSet(entry->model[0], entry->pos.x, entry->pos.y, entry->pos.z);
            Hu3DModelRotSet(entry->model[0], entry->scale.x, entry->scale.y, entry->scale.z);
        }
        if (omPauseChk() + D_800D6A90_main == 0) {
            entry->unk0E++;
        }
    }
}

// Take a free log of a kind and part (whole, first half, second half).
s16 logJam_LogCreate(s16 row, s16 col) {
    LogJamEntry78 *entry;
    s32 i;

    if (logJam_Log == NULL) {
        return -1;
    }
    for (i = 0, entry = logJam_Log; i < 32; i++, entry++) {
        if (entry->active == 0) {
            entry->model[0] = logJam_LogModelLink(row, col);
            if (entry->model[0] != -1) {
                Hu3DModelAttrChange(entry->model[0], 4, 0);
            }
            entry->active = 1;
            entry->row = row;
            entry->unk0C = 0;
            entry->unk0E = 0;
            return i;
        }
    }
    return -1;
}

// Log by number.
LogJamEntry78 *logJam_LogGet(s16 index) {
    if (logJam_Log == NULL) {
        return NULL;
    }
    return &logJam_Log[index];
}

// Set a log's position.
void logJam_LogPosSet(s16 index, f32 x, f32 y, f32 z) {
    LogJamEntry78 *entry;

    if (logJam_Log != NULL) {
        entry = &logJam_Log[index];
        if (entry->active != 0) {
            entry->pos.x = x;
            entry->pos.y = y;
            entry->pos.z = z;
        }
    }
}

// Set a log's rotation.
void logJam_LogRotSet(s16 index, f32 xz, f32 y, f32 z) {
    LogJamEntry78 *entry;

    if (logJam_Log != NULL) {
        entry = &logJam_Log[index];
        if (entry->active != 0) {
            entry->scale.x = xz;
            entry->scale.y = y;
            entry->scale.z = xz;
        }
    }
}

// Remove all logs and free the pool.
void logJam_LogClose(void) {
    LogJamEntry78 *entry;
    s32 i;

    if (logJam_Log != NULL) {
        for (i = 0, entry = logJam_Log; i < 32; i++, entry++) {
            if (entry->active != 0) {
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
    LogJamEntry78 *entry;
    s32 i;

    if (logJam_Log != NULL) {
        entry = &logJam_Log[index];
        if (entry->active != 0) {
            for (i = 0; i < 3; i++) {
                if (entry->model[i] != -1) {
                    Hu3DModelKill(entry->model[i]);
                    entry->model[i] = -1;
                }
            }
            entry->row = entry->unk0C = entry->unk0E = entry->active = 0;
            entry->pos.x = entry->pos.y = entry->pos.z = 0.0f;
            entry->scale.x = entry->scale.y = entry->scale.z = 0.0f;
            entry->unk28.x = entry->unk28.y = entry->unk28.z = 0.0f;
            memset(&entry->unk34, 0, sizeof(entry->unk34));
            memset(&entry->unk54, 0, sizeof(entry->unk54));
            entry->unk74 = 0;
        }
    }
}

extern LogJamColor logJam_PuffColor;
extern const Vec logJam_ZeroVec;
extern const Vec logJam_HalfPuffScale;
void logJam_LogHalfUpdate(LogJamEntry78 *entry);

// Replace a log with its two halves.
void logJam_LogSplit(s16 index) {
    Vec pos = logJam_ZeroVec;
    Vec scale = logJam_HalfPuffScale;
    LogJamEntry78 *entry;
    s32 row;
    f32 x;
    f32 y;
    f32 z;
    s32 i;
    s16 id;

    if (logJam_Log == NULL) {
        return;
    }
    entry = &logJam_Log[index];
    if (entry->active == 0) {
        return;
    }
    row = entry->row;
    x = entry->pos.x;
    y = entry->pos.y;
    z = entry->pos.z;
    pos.x = entry->pos.x;
    pos.y = entry->pos.y;
    pos.z = entry->pos.z;
    logJam_PuffStart(&pos, NULL, &scale, 1.0f, (RGBA *)&logJam_PuffColor);
    logJam_LogKill(index);
    for (i = 0; i < 2; i++) {
        id = logJam_LogCreate(row, i + 1);
        if (id != -1) {
            entry = &logJam_Log[id];
            entry->pos.x = x;
            entry->pos.y = y;
            entry->pos.z = z;
            entry->unk34.side = i;
            entry->unk34.timer = 0;
            entry->unk74 = logJam_LogHalfUpdate;
            entry->unk74(entry);
        }
    }
}

const Vec logJam_ZeroVec = { 0.0f, 0.0f, 0.0f };

const Vec logJam_HalfPuffScale = { 0.5f, 0.5f, 0.5f };

// Let a half fly off, fall and rock on the ground.
void logJam_LogHalfUpdate(LogJamEntry78 *entry) {
    Vec pos = logJam_ZeroVec;
    Vec scale = logJam_HalfPuffScale;
    f32 amp;

    switch (entry->unk34.timer) {
        case 0:
            if (entry->unk34.side == 0) {
                entry->unk28.x = ((f32)(u8)(rand8() % 100) * 0.01 * 0.02 + 0.03f) * 100.0;
                entry->unk54.vel = -((f32)(u8)(rand8() % 100) * 0.01 * 0.75 + 4.0);
                entry->unk54.base = -90.0f;
            } else {
                entry->unk28.x = -(((f32)(u8)(rand8() % 100) * 0.01 * 0.02 + 0.03f) * 100.0);
                entry->unk54.vel = (f32)(u8)(rand8() % 100) * 0.01 * 0.75 + 4.0;
                entry->unk54.base = 90.0f;
            }
            entry->unk28.y = (f32)(u8)(rand8() % 100) * 0.01 * 2.0 + 0.11f * 100.0;
            entry->unk28.z = (f32)(u8)(rand8() % 100) * 0.01 * (0.0125f * 100.0) + 0.00625f * 100.0;
            entry->unk34.timer++;
            break;
        case 1:
            entry->scale.z += entry->unk54.vel;
            entry->unk28.y -= 1.6333001f;
            if (entry->pos.y <= 0.0f) {
                entry->pos.y = 0.0f;
                entry->unk28.x = entry->unk28.y = entry->unk28.z = 0.0f;
                entry->unk54.amp = 20.0f;
                entry->unk54.decay = 1.0f;
                entry->unk54.angle = 0.0f;
                entry->unk54.speed = 55.0f;
                entry->unk34.timer++;
                pos.x = entry->pos.x;
                pos.y = entry->pos.y;
                pos.z = entry->pos.z;
                logJam_PuffStart(&pos, NULL, &scale, 1.0f, (RGBA *)&logJam_PuffColor);
            }
            break;
        case 2:
            entry->unk54.angle += entry->unk54.speed;
            if (entry->unk54.angle >= 360.0f) {
                entry->unk54.angle -= 360.0f;
            }
            amp = entry->unk54.amp - entry->unk54.decay;
            if (amp > 0.0f) {
                entry->unk54.amp = amp;
            } else {
                entry->unk54.amp = 0.0f;
            }
            entry->scale.z = sindf(entry->unk54.angle) * entry->unk54.amp + entry->unk54.base;
            if (entry->unk0C == 0) {
                entry->unk0C = 1;
            }
            break;
    }
    entry->pos.x += entry->unk28.x;
    entry->pos.y += entry->unk28.y;
    entry->pos.z += entry->unk28.z;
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
s16 logJam_LogModelLink(s16 row, s16 col) {
    if (logJam_LogModel == NULL) {
        return -1;
    }
    return Hu3DModelLink(logJam_LogModel[row * 3 + col]);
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

    D_800EC1C0_minigame[D_800EBE28_minigame++] = obj;
}

typedef struct LogJamCloud {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 group;
    /* 0x04 */ s16 angle;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ f32 scale;
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 scaleX;
    /* 0x18 */ f32 scaleY;
    /* 0x1C */ f32 speed;
    /* 0x20 */ s32 unk20;
} LogJamCloud; // sizeof 0x24

extern LogJamCloud *logJam_Cloud;

typedef struct LogJamXY {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} LogJamXY;

extern f32 logJam_CloudScale[];
extern LogJamXY logJam_CloudPos[];
s32 logJam_SprFileLoad(s32 arg0);
void logJam_CloudUpdate(omObjData *obj);

// Create the scenery models, the backdrop sprites and the clouds.
void logJam_BgInit(omObjData *obj) {
    LogJamCloud *cloud;
    s16 model;
    s16 grp;
    s16 i;
    s16 j;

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
    logJam_SprData->unk00 = logJam_SprFileLoad(0x34000C);
    grp = HuSprGrpCreate(3, 0);
    HuSprResSet(grp, 0, logJam_SprData->unk00, 0);
    HuSprPosSet(grp, 0, 160, 120);
    HuSprAnmModeSet(grp, 0, 0);
    HuSprImageSet(grp, 0, 0);
    HuSprAttrSet(grp, 0, 0x4000580C);
    HuSprPriSet(grp, 0, 0xFF00);
    HuSprResSet(grp, 1, logJam_SprData->unk08 = logJam_SprFileLoad(0x340010), 0);
    HuSprPosSet(grp, 1, 0, 40);
    HuSprAnmModeSet(grp, 1, 0);
    HuSprImageSet(grp, 1, 0);
    HuSprAttrSet(grp, 1, 0x4000580C);
    HuSprPriSet(grp, 1, 0xFF01);
    HuSprAlphaSet(grp, 1, 200);
    HuSprResSet(grp, 2, logJam_SprData->unk02 = logJam_SprFileLoad(0x34000D), 0);
    HuSprPosSet(grp, 2, 0, 0);
    HuSprAnmModeSet(grp, 2, 0);
    HuSprImageSet(grp, 2, 0);
    HuSprAttrSet(grp, 2, 0x403C);
    HuSprPriSet(grp, 2, 0xFFFF);
    logJam_SprData->unk04 = logJam_SprFileLoad(0x34000E);
    logJam_SprData->unk0A = logJam_SprFileLoad(0x340011);
    logJam_Cloud = HuMemAllocTag(0xB4, 0x7918);
    cloud = logJam_Cloud;
    for (i = 0; i < 5; i++, cloud++) {
        cloud->unk00 = i;
        cloud->group = HuSprGrpCreate(2, 0);
        cloud->angle = rand8() % 360;
        cloud->scale = logJam_CloudScale[i];
        cloud->x = logJam_CloudPos[i].x;
        cloud->y = logJam_CloudPos[i].y;
        cloud->scaleX = cloud->scaleY = 1.0f;
        cloud->speed = -0.5f;
        cloud->unk20 = 0;
        for (j = 0; j < 2; j++) {
            if (j == 0) {
                HuSprResSet(cloud->group, 0, logJam_SprData->unk04, 0);
            } else {
                HuSprResSet(cloud->group, j, logJam_SprData->unk0A, 0);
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
        spr->unk_48 = cloud->x;
        spr->unk_4C = cloud->y;
        spr = HuSprGet(cloud->group, 1);
        spr->unk_48 = cloud->x;
        spr->unk_4C = cloud->y;
        cloud->angle += (u8)(rand8() % 7) + 2;
        if (cloud->angle >= 360) {
            cloud->angle -= 360;
        }
    }
}

// Load a sprite image from the data.
s32 logJam_SprFileLoad(s32 arg0) {
    s16 temp_s1;
    void *temp_v0;

    temp_v0 = DataRead(arg0);
    temp_s1 = HuSprResRead(temp_v0);
    DataClose(temp_v0);
    return temp_s1 & 0xFFFF;
}

extern s16 logJam_TallyX[];
void logJam_TallyUpdate(omObjData *obj);

// Create the tally marks of both teams.
void logJam_TallyCreate(void) {
    UnkLogJam0C *grp;
    s32 i;
    s32 j;
    s32 x;

    logJam_SprData->digits = logJam_SprFileLoad(0x34000F);
    grp = logJam_Tally = HuMemAllocTag(0x18, 0x7918);
    for (i = 0; i < 2; i++, grp++) {
        x = logJam_TallyX[i];
        memset(grp, 0, 0xC);
        grp->index = i;
        grp->group = HuSprGrpCreate(10, 0);
        for (j = 0; j < 10; j++) {
            HuSprResSet(grp->group, j, logJam_SprData->digits, 0);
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
    UnkLogJam0C *p;
    f32 scale;
    s32 i;
    s32 j;
    s16 value;
    s32 tens;
    s16 ones;
    s32 total;

    for (i = 0, p = logJam_Tally; i < 2; i++, p++) {
        value = p->unk_08;
        total = (tens = (s16)(value / 5)) + (s16)(value % 5);
        if (p->prev != value) {
            for (j = 0; j < 10; j++) {
                HuSprAlphaSet(p->group, j, 0x100);
                HuSprScaleSet(p->group, j, 1.0f, 1.0f);
            }
            p->timer = 15;
            if (total != 0) {
                p->member = total - 1;
            }
        }
        if (p->timer > 0) {
            if (p->timer == 1) {
                scale = 0.0f;
            } else {
                scale = p->timer / 15.0f;
            }
            HuSprAlphaSet(p->group, p->member, (s32)((1.0f - scale) * 256.0f));
            HuSprScaleSet(p->group, p->member, scale + 1.0f, scale + 1.0f);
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
        p->prev = p->unk_08;
    }
}

// Set a team's score.
void logJam_TallySet(s16 arg0, s16 arg1) {
    UnkLogJam0C *temp = &logJam_Tally[arg0];

    temp->unk_08 = arg1;
}

typedef struct LogJamFx34 {
    /* 0x00 */ u16 active;
    /* 0x02 */ s16 model;
    /* 0x04 */ LogJamColor color;
    /* 0x08 */ f32 frame;
    /* 0x0C */ f32 speed;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec vel;
    /* 0x28 */ Vec scale;
} LogJamFx34; // sizeof 0x34

extern LogJamFx34 *logJam_Puff;
extern LogJamFx34 *logJam_MissFx;
void logJam_SprModelFrameSet(u16 modelId, HuSprite_Unk84_Struct *arg1, u16 arg2, RGBA *arg3);

extern omObjData *logJam_PuffObj;
s32 logJam_SprModelCreate(HuSprite_Unk84_Struct *arg0, RGBA *arg1);
s32 logJam_SprModelCopy(HuSprite_Unk84_Struct *arg0, u16 arg1, RGBA *arg2);
void logJam_PuffUpdate(void);

// Create the pool of puff effects.
void logJam_PuffInit(void) {
    HuSprite_Unk84_Struct *spr;
    LogJamFx34 *fx;
    s32 i;
    HmfModel *model;

    spr = HuSprResGet(logJam_SprData->sprite = logJam_SprFileLoad(0xB));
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
        model->unk40 = 0.0f;
    }
}

// Animate the puff effects.
void logJam_PuffUpdate(void) {
    HuSprite_Unk84_Struct *spr;
    LogJamFx34 *fx;
    HmfModel *model;
    s32 i = 0;

    spr = HuSprResGet(logJam_SprData->sprite);
    for (fx = logJam_Puff; i < 8; i++, fx++) {
        if (fx->active == 0) {
            continue;
        }
        model = &HmfModelData[fx->model];
        if (model->unk18 & 4) {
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
        if ((s32)fx->frame >= spr->unk10) {
            fx->active = 0;
            fx->frame = 0.0f;
            model->unk18 |= 4;
        }
    }
}

// Start a puff at a position.
s32 logJam_PuffStart(Vec *pos, Vec *vel, Vec *scale, f32 speed, RGBA *color) {
    HuSprite_Unk84_Struct *spr;
    LogJamFx34 *fx;
    HmfModel *model;
    s32 i;

    spr = HuSprResGet(logJam_SprData->sprite);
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
        model->unk40 = 0.0f;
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
    LogJamFx34 *fx;
    s32 i;
    HmfModel *model;

    spr = HuSprResGet(logJam_SprData->sprite2 = logJam_SprFileLoad(0x340012));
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
        model->unk40 = 0.0f;
    }
}

// Animate the wrong button effect.
void logJam_MissFxUpdate(void) {
    HuSprite_Unk84_Struct *spr;
    LogJamFx34 *fx;
    HmfModel *model;
    s32 i = 0;

    spr = HuSprResGet(logJam_SprData->sprite2);
    for (fx = logJam_MissFx; i < 8; i++, fx++) {
        if (fx->active == 0) {
            continue;
        }
        model = &HmfModelData[fx->model];
        if (model->unk18 & 4) {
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
        if ((s32)fx->frame >= spr->unk10) {
            fx->active = 0;
            fx->frame = 0.0f;
            model->unk18 |= 4;
        }
    }
}

// Start the wrong button effect at a position.
s32 logJam_MissFxStart(Vec *pos, Vec *vel, Vec *scale, f32 speed, RGBA *color) {
    HuSprite_Unk84_Struct *spr;
    LogJamFx34 *fx;
    HmfModel *model;
    s32 i;

    spr = HuSprResGet(logJam_SprData->sprite2);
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
        model->unk40 = 0.0f;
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
    for (i = 1; i < D_800D1FF0_main; i++) {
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
extern char D_800D5218_main[];
extern s32 fontcolor;
void logJam_CameraMoveTo(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 zoom, s32 time);

// Debug controls for moving the camera.
void logJam_CameraDebug(void) {
    LogJamCamTest cam = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    f32 speed = 1.0f;

    switch (logJam_CameraDebugMode) {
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
                logJam_CameraMoveTo(cam.pos.x, cam.pos.y, cam.pos.z, cam.rot.x, cam.rot.y, cam.rot.z, cam.zoom, 1);
            }
            sprintf(D_800D5218_main, "CAMERA TEST_MODE");
            print8(logJam_DebugX + 20, logJam_DebugY + 80, D_800D5218_main);
            sprintf(D_800D5218_main, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", Center.x, Center.y, Center.z);
            print8(logJam_DebugX + 20, logJam_DebugY + 88, D_800D5218_main);
            sprintf(D_800D5218_main, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", CRot.x, CRot.y, CRot.z);
            print8(logJam_DebugX + 20, logJam_DebugY + 96, D_800D5218_main);
            sprintf(D_800D5218_main, " ZOOM   %3.3f ", CZoom);
            print8(logJam_DebugX + 20, logJam_DebugY + 104, D_800D5218_main);
            break;
        case 2:
            if ((D_800CDA7C_main[0] & 0x100) || (D_800CDA7C_main[0] & 0x1)) {
                logJam_DebugX++;
            }
            if (D_800CDA7C_main[0] & 0x202) {
                logJam_DebugX--;
            }
            if (D_800CDA7C_main[0] & 0x404) {
                logJam_DebugY++;
            }
            if (D_800CDA7C_main[0] & 0x808) {
                logJam_DebugY--;
            }
            fontcolor = 8;
            sprintf(D_800D5218_main, "CAMERA TEST_MODE ");
            print8(logJam_DebugX + 20, logJam_DebugY + 80, D_800D5218_main);
            sprintf(D_800D5218_main, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", Center.x, Center.y, Center.z);
            print8(logJam_DebugX + 20, logJam_DebugY + 88, D_800D5218_main);
            sprintf(D_800D5218_main, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", CRot.x, CRot.y, CRot.z);
            print8(logJam_DebugX + 20, logJam_DebugY + 96, D_800D5218_main);
            sprintf(D_800D5218_main, " ZOOM   %3.3f ", CZoom);
            print8(logJam_DebugX + 20, logJam_DebugY + 104, D_800D5218_main);
            break;
        case 3:
            logJam_CameraDebugMode = 0;
            break;
    }
    if (D_800D5558_main[0] & 0x10) {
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
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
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
    logJam_CameraSaved[index].unk1C = logJam_CameraSaved[index].unk20 = 0.0f;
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
f32 logJam_AngleApproach(f32 a, f32 b, f32 rate) {
    f32 diff;
    f32 step;

    if (a >= 360.0) {
        a -= 360.0;
    } else if (a < 0.0) {
        a += 360.0;
    }
    if (b >= 360.0) {
        b -= 360.0;
    } else if (b < 0.0) {
        b += 360.0;
    }
    diff = fmod(a - b + 360.0, 360.0);
    if (diff < 180.0) {
        if (diff <= rate) {
            step = diff;
        } else {
            step = rate;
        }
    } else if (360.0 - diff <= rate) {
        step = -(360.0 - diff);
    } else {
        step = -rate;
    }
    step += b;
    if (step >= 360.0) {
        step -= 360.0;
    } else if (step < 0.0) {
        step += 360.0;
    }
    return step;
}

// Interpolate between two values.
f32 logJam_Lerp(f32 arg0, f32 arg1, f32 arg2) {
    return arg1 + (arg0 * (arg2 - arg1));
}

// Interpolate between two angles.
f32 logJam_AngleLerp(f32 a, f32 b, f32 c) {
    return logJam_AngleApproach(c, b, __builtin_fabsf(logJam_AngleDiff(c, b) * a));
}

// Move a value toward a goal by a step.
f32 logJam_Approach(f32 current, f32 target, f32 step) {
    if (__builtin_fabs(current - target) < step) {
        return current;
    }
    if (current < target) {
        step = -step;
    }
    return target + step;
}

// Store a 32 bit value in an object's work bytes.
void logJam_PtrSet(omObjData *arg0, u32 color) {
    arg0->work[0] = color >> 24;
    arg0->work[1] = (color >> 16) & 0xFF;
    arg0->work[2] = (color >> 8) & 0xFF;
    arg0->work[3] = color & 0xFF;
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
    /* 0x02 */ u16 frame;
    /* 0x04 */ char unk04[8];
} LogJamMotionInfo;

typedef struct LogJamObjData {
    /* 0x00 */ char unk00[0xE8];
    /* 0xE8 */ LogJamMotionInfo *motions;
} LogJamObjData;

// Blend to another motion.
void logJam_MotionShift(omObjData *obj, s16 motion, s32 arg2) {
    HmfModel *model = &HmfModelData[obj->model[0]];
    LogJamMotionInfo *info;

    Hu3DMotionShiftSet(obj->model[0], obj->motion[motion], 0, arg2, 0);
    info = &((LogJamObjData *)obj->data)->motions[motion];
    if (info->flags & 1) {
        model->unk05 = 2;
    } else {
        model->unk05 = 0;
    }
    model->unk54 = info->frame;
}

// Blend to another motion, starting at a given frame.
void logJam_MotionShiftAt(omObjData *obj, s16 motion, s16 value) {
    HmfModel *model = &HmfModelData[obj->model[0]];

    logJam_MotionShift(obj, motion, 5);
    model->unk4C = value;
}

typedef struct LogJamKey {
    u16 flags;
    u16 len;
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

    m->unk02 = ((u8 *)&obj->motion[index])[1];
    m->unk44 = 1.0f;
    m->unk40 = 1.0f;
    m->unk48 = 1.0f;
    m->unk04 = 0xFF;
    m->unk40 = frame;
    key = &((LogJamMotWork *)obj->data)->keys[index];
    if (key->flags & 1) {
        m->unk03 = 2;
    } else {
        m->unk03 = 0;
    }
    m->unk48 = key->len;
}

// Freeze the current motion.
void logJam_MotionStop(omObjData *obj) {
    HmfModel *model = &HmfModelData[obj->model[0]];

    model->unk44 = 0.0f;
}

extern s8 HmfPauseF;

// Finish a motion blend when its time is up.
void logJam_MotionShiftCheck(omObjData *obj) {
    f32 frame = 0.0f;
    HmfModel *m = &HmfModelData[obj->model[0]];

    if (m->unk04 != 0xFF) {
        if (HmfPauseF == 0) {
            frame = m->unk0E + 2;
        }
        if (m->unk0C <= frame) {
            m->unk02 = m->unk04;
            m->unk40 = m->unk4C;
            m->unk03 = m->unk05;
            m->unk48 = m->unk54;
            m->unk04 = 0xFF;
            m->unk44 = 1.0f;
        }
    }
}

// Update the player's seventh model through the shared minigame code.
void logJam_ShadowUpdate(omObjData *obj) {
    if (obj->model[6] != -1) {
        MgModelMotionRewind(obj->model[6]);
    }
}

extern void *D_800D1358_main;
extern void *D_800D04B4_main;
extern s16 D_800CD1B0_main;
extern f32 D_800D5A00_main[][4][4];
extern s16 D_800D138A_main;
s32 Hu3DObjIndexGet(HmfData *, s32);
void Hu3DMotionExec(HmfData *, f32, D_800CCF58_main_Struct *, s32);
void Hu3DMotionBlendExec(HmfData *, f32, f32);
void Hu3DNodeMtxWalk(HmfData *, s16, s16);

// Matrix of a named attachment point on a model.
void logJam_HookMtxGet(s16 index, s32 arg1, Mtx *mtx) {
    HmfModel *model = &HmfModelData[index];
    HmfData *hmf = model->hmf;
    s32 idx = Hu3DObjIndexGet(hmf, arg1);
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
    Hu3DNodeMtxWalk(hmf, 0, idx);
    if (D_800CD1B0_main >= 2) {
        osSyncPrintf("Mtx Made Over\n");
    }
}

void Hu3DMtxScaleApply(Mtx *, f32, f32, f32);
void Hu3DMtxCat(Mtx *, Mtx *, s32);
void logJam_HookMtxGet(s16, s32, Mtx *);

// Matrix of an attachment point in world space.
void logJam_HookWorldMtxGet(omObjData *obj, s32 arg1, s32 arg2) {
    Mtx sp10;
    Mtx sp50;

    HuMtxIdentF(&sp10);
    Hu3DMtxTransApply(&sp10, obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DMtxRotApply(&sp10, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DMtxScaleApply(&sp10, obj->scale.x, obj->scale.y, obj->scale.z);
    logJam_HookMtxGet(obj->model[0], arg1, &sp50);
    Hu3DMtxCat(&sp50, &sp10, arg2);
}

// Make a model that shows a sprite animation.
s32 logJam_SprModelCreate(HuSprite_Unk84_Struct *arg0, RGBA *arg1) {
    HmfData *temp_s4;
    Gfx *temp_v0_0;
    Gfx *temp_v0_2;
    s32 temp_s0;
    s32 temp_v0;
    s32 var_a2;
    s32 var_s1;

    temp_v0_0 = temp_v0_2 = HuMemAlloc(0x10000);
    temp_v0 = Hu3DDisplayListModelCreate(0x8C1, temp_v0_0, 4);
    temp_s4 = HmfModelData[temp_v0].hmf;
    temp_s4->unk60->unk50 |= 0x01010000;
    HuMemFree(temp_s4->unk3C);
    temp_s4->unk3C = HuMemAllocTag(0x18, D_800CDD6A_main);
    logJam_SprModelGfxBuild(arg0, temp_s4, 1.0f, 0, 0);
    gSPDisplayList(temp_v0_2++, osVirtualToPhysical(logJam_SprGfxSetup));
    gDPPipeSync(temp_v0_2++);
    gDPSetCycleType(temp_v0_2++, G_CYC_1CYCLE);
    gDPPipeSync(temp_v0_2++);
    gSPClearGeometryMode(temp_v0_2++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(temp_v0_2++, G_ZBUFFER | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR);
    gDPSetColorDither(temp_v0_2++, G_CD_NOISE);
    gDPSetTexturePersp(temp_v0_2++, G_TP_NONE);
    gDPSetTextureFilter(temp_v0_2++, G_TF_BILERP);
    gDPSetTextureConvert(temp_v0_2++, G_TC_FILT);
    gDPSetAlphaDither(temp_v0_2++, G_AD_PATTERN);
    gDPSetAlphaCompare(temp_v0_2++, G_AC_NONE);
    gDPSetBlendColor(temp_v0_2++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(temp_v0_2++);
    gDPSetRenderMode(temp_v0_2++, G_RM_AA_ZB_XLU_SURF, G_RM_NOOP2);
    if (arg0->unk18 & 0x8000) {
        gDPSetCombineLERP(temp_v0_2++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
    } else {
        gDPSetCombineLERP(temp_v0_2++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    }
    gDPPipeSync(temp_v0_2++);
    gSPEndDisplayList(temp_v0_2++);
    temp_s0 = (u32)temp_v0_2 - (u32)temp_v0_0;
    temp_s4->unk3C->unk10 = HuMemAllocTag(temp_s0, temp_s4->unk0E);
    bcopy(temp_v0_0, temp_s4->unk3C->unk10, temp_s0);
    HuMemFree(temp_v0_0);
    temp_v0_0 = temp_v0_2 = HuMemAlloc(0x10000);
    gSPTexture(temp_v0_2++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(temp_v0_2++, G_TP_PERSP);
    if (arg0->unk1A >= 2) {
        gDPSetTextureLUT(temp_v0_2++, G_TT_RGBA16);
        if (arg0->unk18 == 4) {
            gDPLoadTLUT_pal16(temp_v0_2++, 0, arg0->unk0C);
        } else {
            gDPLoadTLUT_pal256(temp_v0_2++, arg0->unk0C);
        }
        gDPPipeSync(temp_v0_2++);
        var_a2 = 2;
    } else {
        gDPSetTextureLUT(temp_v0_2++, G_TT_NONE);
        gDPPipeSync(temp_v0_2++);
        var_a2 = (arg0->unk18 & 0x8000) ? 4 : 0;
    }
    switch (arg0->unk18 & 0xFFF) {
        case 4:
            gDPLoadTextureBlock_4b(temp_v0_2++, 0x02000000, var_a2,
                                   arg0->unk00->unk04, arg0->unk00->unk06, 0,
                                   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 8:
            gDPLoadTextureBlock(temp_v0_2++, 0x02000000, var_a2, G_IM_SIZ_8b,
                                arg0->unk00->unk04, arg0->unk00->unk06, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 16:
            gDPLoadTextureBlock(temp_v0_2++, 0x02000000, var_a2, G_IM_SIZ_16b,
                                arg0->unk00->unk04, arg0->unk00->unk06, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
    }
    gDPPipeSync(temp_v0_2++);
    gSPSegment(temp_v0_2++, 0x01, osVirtualToPhysical(temp_s4->unk44[0]));
    gSPVertex(temp_v0_2++, 0x01000000, 4, 0);
    gSP2Triangles(temp_v0_2++, 0, 1, 2, 0, 1, 3, 2, 0);
    gSPClearGeometryMode(temp_v0_2++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(temp_v0_2++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(temp_v0_2++);
    gSPEndDisplayList(temp_v0_2++);
    temp_s0 = (u32)temp_v0_2 - (u32)temp_v0_0;
    temp_s4->unk3C->unk14 = HuMemAllocTag(temp_s0, temp_s4->unk0E);
    bcopy(temp_v0_0, temp_s4->unk3C->unk14, temp_s0);
    HuMemFree(temp_v0_0);
    for (var_s1 = 0; var_s1 < D_800D1FF0_main; var_s1++) {
        temp_v0_2 = temp_s4->unk3C->unk00[var_s1 + 1] = HuMemAllocTag(0x100, temp_s4->unk0E);
        gDPPipeSync(temp_v0_2++);
        gSPSegment(temp_v0_2++, 0x02, osVirtualToPhysical(arg0->unk00->unk00));
        gSPDisplayList(temp_v0_2++, osVirtualToPhysical(temp_s4->unk3C->unk10));
        gDPSetPrimColor(temp_v0_2++, 0, 0, arg1->r, arg1->g, arg1->b, arg1->a);
        gDPPipeSync(temp_v0_2++);
        gSPDisplayList(temp_v0_2++, osVirtualToPhysical(temp_s4->unk3C->unk14));
        gDPPipeSync(temp_v0_2++);
        gSPEndDisplayList(temp_v0_2++);
    }
    temp_s4->unk3C->unk00[0] = temp_s4->unk3C->unk00[D_800D2008_main + 1];
    return temp_v0;
}

// Make another sprite model that shares the first one's images.
s32 logJam_SprModelCopy(HuSprite_Unk84_Struct *arg0, u16 arg1, RGBA *arg2) {
    HmfModel *model = &HmfModelData[arg1];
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
        gSPSegment(gfx++, 0x02, osVirtualToPhysical(arg0->unk00->unk00));
        gSPDisplayList(gfx++, osVirtualToPhysical(dst->unk3C->unk10));
        gDPSetPrimColor(gfx++, 0, 0, arg2->r, arg2->g, arg2->b, arg2->a);
        gDPPipeSync(gfx++);
        gSPDisplayList(gfx++, osVirtualToPhysical(dst->unk3C->unk14));
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
    dst->unk3C->unk00[0] = dst->unk3C->unk00[D_800D2008_main + 1];
    return id;
}

// Show one frame of a sprite model.
void logJam_SprModelFrameSet(u16 modelId, HuSprite_Unk84_Struct *arg1, u16 arg2, RGBA *arg3) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *temp_s3 = model->hmf;
    HmfModelData_Unk64_Unk3C_Struct *temp_v1 = temp_s3->unk3C;
    Gfx *temp_s0 = temp_v1->unk00[D_800D2008_main + 1];

    temp_v1->unk00[0] = temp_s0;
    gDPPipeSync(&temp_s0[0]);
    gSPSegment(&temp_s0[1], 0x02, osVirtualToPhysical(arg1->unk00[arg2].unk00));
    gSPDisplayList(&temp_s0[2], osVirtualToPhysical(temp_s3->unk3C->unk10));
    gDPSetPrimColor(&temp_s0[3], 0, 0, arg3->r, arg3->g, arg3->b, arg3->a);
    gDPPipeSync(&temp_s0[4]);
    gSPDisplayList(&temp_s0[5], osVirtualToPhysical(temp_s3->unk3C->unk14));
    gDPPipeSync(&temp_s0[6]);
    gSPEndDisplayList(&temp_s0[7]);
}

// Build the vertices and display list for one sprite model frame.
s32 logJam_SprModelGfxBuild(HuSprite_Unk84_Struct *arg0, HmfData *arg1, f32 arg2, u16 arg3, u16 arg4) {
    Vtx *temp_s7;
    Vtx *var_s1;
    Vtx_t *var_t0;
    Vtx_t *var_a3;
    s32 var_a2;
    s32 temp_s4;
    s32 temp_a1;
    s32 sp24;
    s32 temp_f2;
    s32 var_s0;
    s32 var_s2;
    s32 sp2C;
    s32 temp_lo;
    s32 temp_s3;
    s32 var_s0_2;
    s32 var_a2_2;

    if (arg0->unk1A >= 2) {
        var_a2 = 0x800;
    } else {
        var_a2 = 0x1000;
    }
    temp_s4 = arg0->unk00->unk04;
    temp_a1 = arg0->unk00->unk06;
    sp24 = temp_s4 * 100.0 * arg2 / 32.0;
    temp_f2 = temp_a1 * 100.0 * arg2 / 32.0;
    if ((arg0->unk18 & 0xFFF) == 4) {
        var_s0 = ((temp_s4 + 1) & 0xFFFE) * temp_a1 * 4;
    } else {
        var_s0 = temp_s4 * temp_a1 * arg0->unk18;
    }
    var_s0 = (var_s0 < 0) ? (var_s0 + 7) : var_s0;
    var_s0 >>= 3;
    var_s2 = var_s0 / var_a2;
    if (var_s2 <= 0) {
        var_s2 = 1;
    }
    sp2C = temp_a1 / var_s2;
    temp_lo = temp_f2 / var_s2;
    temp_s3 = var_s2 * 4;
    temp_s7 = var_s1 = HuMemAllocTag(temp_s3 * sizeof(Vtx), arg1->unk0E);
    memset(temp_s7, 0, temp_s3 * sizeof(Vtx));
    for (var_s0_2 = 0; var_s0_2 < var_s2; var_s0_2++, var_s1 += 4) {
        var_s1[0].v.ob[0] = (s32)(sp24 * 0.5);
        var_s1[0].v.ob[1] = (s32)(temp_f2 * 0.5 - temp_lo * var_s0_2);
        var_s1[0].v.tc[0] = (temp_s4 - 1) * 64;
        var_s1[0].v.tc[1] = 0;
        var_s1[1].v.ob[0] = (s32)(sp24 * 0.5);
        var_s1[1].v.ob[1] = (s32)(temp_f2 * 0.5 - temp_lo * (var_s0_2 + 1));
        var_s1[1].v.tc[0] = (temp_s4 - 1) * 64;
        var_s1[1].v.tc[1] = (sp2C - 1) * 64;
        var_s1[2].v.ob[0] = (s32) - (sp24 * 0.5);
        var_s1[2].v.ob[1] = (s32)(temp_f2 * 0.5 - temp_lo * var_s0_2);
        var_s1[2].v.tc[0] = 0;
        var_s1[2].v.tc[1] = 0;
        var_s1[3].v.ob[0] = (s32) - (sp24 * 0.5);
        var_s1[3].v.ob[1] = (s32)(temp_f2 * 0.5 - temp_lo * (var_s0_2 + 1));
        var_s1[3].v.tc[0] = 0;
        var_s1[3].v.tc[1] = (sp2C - 1) * 64;
        for (var_a2_2 = 0; var_a2_2 < 4; var_a2_2++) {
            var_s1[var_a2_2].v.ob[0] += arg3;
            var_s1[var_a2_2].v.ob[1] += arg4;
            var_s1[var_a2_2].v.ob[2] = 0;
            var_s1[var_a2_2].v.flag = 0;
            var_s1[var_a2_2].v.cn[3] = 0xFF;
            var_s1[var_a2_2].v.cn[0] = var_s1[var_a2_2].v.cn[1] = var_s1[var_a2_2].v.cn[2] = 0;
        }
    }
    var_s1 = temp_s7;
    for (var_s0_2 = 0; var_s0_2 < D_800D1FF0_main; var_s0_2++) {
        arg1->unk44[var_s0_2] = HuMemAllocTag(temp_s3 * sizeof(Vtx), arg1->unk0E);
        var_t0 = &arg1->unk44[var_s0_2]->v;
        var_a3 = &var_s1->v;
        for (var_a2_2 = 0; var_a2_2 < temp_s3; var_a2_2++) {
            *(var_t0++) = *(var_a3++);
        }
    }
    HuMemFree(temp_s7);
    return var_s2;
}
