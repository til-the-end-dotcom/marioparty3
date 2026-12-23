// Hand, Line and Sinker: players, lure, effects, intro and endings. See m201.h for an overview.
#include "m201.h"

// Shared code that has no names yet.
extern s16 MgFlowMusicNo;
extern s32 CharModelFileTbl[][6];
extern u8 omAllPauseF;
void HuParticleEmitterTimerSet(s16, s32);
void HuTexSizeGet(char *, void *);
void Hu3DModelObjAllAttrChange(s16 arg0, s32 arg1, s32 arg2);
void MgFlowInit(void *);
s16 HuAnimDataRead(void *);
void CharVoiceInit(void);
void omMakeGroup(s32, s32);
omObjData **omGetGroupMemberList(s32);
void omAddMember(s32, omObjData *);
void HuCharTexAnimInit(void);
void HmfLightStatSet(s32, s32, s32);
s16 CharFXPlayPlayer(s16, s16);
s16 HuAudFXPlayPlayerChecked(s16, s16);
u16 ModelRead2(s32, s32);
s16 HuSprAnimDataLoad(s32);
s32 HuCharDataIdTableGet(s16, s16, s16);
void Hu3DModelHookSet(s16, s16, const char *);
u8 MgFlowUpdate(void);
void MgFlowStateSet(s32);
void Hu3DModelObjTexScrollSet(s16, f32, f32, s32, s32, char *, s32);
void omSetObjFlagBit(s32, s32);
s32 MgFlowStateGet(void);
double fabs(double);

// Entry point: sets up lights, the camera, the four players and the shared minigame state.
void m201_OverlayMain(void) {
    omObjData *objs[4];
    void *data;
    s32 i;

    omInitObjMan(26, 0);
    omSysObjInit();
    data = DataRead(0x220015);
    m201_animId = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    HmfSprInit(9);
    Hu3DBGColorSet(0, 0x28, 0x78);
    Hu3DBGColorF = 1;
    m201_InitCamera();
    m201_InitEffects();
    CharVoiceInit();
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0x40, 0x40, 0x60);
    HmfLightDirSet(0, 92.0f, 79.0f, 22.0f);
    HmfLightStatSet(0, 1, 1);
    HmfLightColorSet(2, 0x64, 0xFF, 0xFF);
    HmfLightDirSet(2, -115.0f, 6.0f, -33.0f);
    HmfLightStatSet(2, 1, 1);
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) { // The player alone on their team is the fisher.
            m201_fisherNo = i;
            break;
        }
    }
    omAddObj(0, 0, 0, -1, m201_InitSystem);
    omAddObj(6, 6, 0, -1, m201_InitStage);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    objs[0] = omAddObj(20, 6, 18, -1, m201_InitPlayer1);
    objs[1] = omAddObj(20, 6, 18, -1, m201_InitPlayer2);
    objs[2] = omAddObj(20, 6, 18, -1, m201_InitPlayer3);
    objs[3] = omAddObj(20, 6, 18, -1, m201_InitPlayer4);
    omMakeGroup(0, 4);
    for (i = 0; i < 4; i++) {
        if (i == m201_fisherNo) { // Keep the fisher apart. The other three go in group 0.
            m201_fisherObj = objs[i];
        } else {
            omAddMember(0, objs[i]);
        }
    }
    m201_fishObjs = omGetGroupMemberList(0);
    GMesPreload(m201_fontText, 1);
    MgFlowInit(&m201_FlowData);
    MgFlowMusicNo = 45;
    HuCharTexAnimInit();
}

// Resets the shared state, then hands over to the main controller.
void m201_InitSystem(omObjData *obj) {
    m201_unusedC0EC = 0;
    m201_endingObj = 0;
    m201_introObj = 0;
    m201_unusedC0F0 = 0;
    m201_caughtCount = 0;
    obj->func = m201_UpdateSystem;
}

const s16 m201_fontText[] = { -32160, -32159, -32158, 0 };

// Main controller: follows the minigame stage and starts the intro and the ending.
void m201_UpdateSystem(omObjData *obj) {
    M201PlayerWork *work;

    if (m201_exitStarted == 0) {
        switch (MgFlowUpdate()) {
            case STAGE_INTRO: // Opening: create the intro object once.
                if (m201_introObj == NULL) {
                    m201_introStep = 0;
                    m201_introObj = omAddObj(4, 0, 0, -1, m201_ExecIntro);
                    HuAudSeqPlay(0);
                }
                break;
            case STAGE_START:
                break;
            case STAGE_PLAY: // Playing: finish early when all three fish are caught.
                if (m201_caughtCount == FISH_COUNT) {
                    MgFlowStateSet(STAGE_RESULT);
                }
                break;
            case STAGE_RESULT: // Play is over: run the ending for whichever side won.
                if (m201_endingObj == NULL) {
                    if (m201_caughtCount == FISH_COUNT) {
                        m201_endingObj = omAddObj(4, 0, 0, -1, m201_ExecFisherWin);
                        m201_endingObj->work[1] = 0;
                    } else {
                        m201_endingObj = omAddObj(4, 0, 0, -1, m201_ExecFishWin);
                        m201_endingObj->work[1] = 0;
                    }
                    m201_endingObj->work[0] = 0;
                } else if (m201_endingObj->work[0] == 1) {
                    omDelObj(m201_endingObj);
                    MgFlowStateSet(STAGE_ENDING);
                }
                break;
            case STAGE_ENDING:
                break;
            case STAGE_EXIT: // Fade out.
                WipeCreateOut(0, 20);
                m201_exitStarted = 1;
                break;
        }
    } else if (WipeStatGet() == 0) {
        // The fade has finished: free the fishing line and leave the minigame.
        work = m201_fisherObj->data;
        m201_KillLineModel(work->lineModel);
        work->lineModel = NULL;
        HuAudSeqFadeOut(30);
        HuAudFXFadeOutAll(30);
        m201_ExitOverlay();
    }
}

// Loads the stage models and prepares the water texture for scrolling.
void m201_InitStage(omObjData *obj) {
    obj->data = HuMemAllocTag(0x24, 0x7918);
    obj->model[0] = ModelRead3(0x220000, 0x699);
    obj->model[1] = ModelRead3(0x220001, 0x1A99);
    obj->model[2] = ModelRead3(0x220003, 0x699);
    Hu3DMotionAttrChange(obj->model[2], 2, 2);
    HuTexSizeGet("m201_3mizu_DEF", &m201_waterTexSize);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    m201_waterScroll = 0.0f;
    obj->func = m201_UpdateWater;
}

// Scrolls the water texture every frame, unless either halt flag is set.
void m201_UpdateWater(omObjData *obj) {
    if ((u16)omPauseChk() + omAllPauseF == 0) {
        m201_waterScroll += 0.1f;
    }
    Hu3DModelObjTexScrollSet(obj->model[1], m201_waterScroll, 0.0f, m201_waterTexSize.w, m201_waterTexSize.h, "m201_00-grid6", 0);
}

// One starter per player. Each only passes its player number to m201_InitPlayer.
void m201_InitPlayer1(omObjData *obj) {
    obj->trans.z = 5000.0f;
    m201_InitPlayer(obj, 0);
}

// Object function that sets up player 2 (index 1). Set by m201_OverlayMain.
void m201_InitPlayer2(omObjData *obj) {
    obj->trans.z = 5000.0f;
    m201_InitPlayer(obj, 1);
}

// Object function that sets up player 3 (index 2). Set by m201_OverlayMain.
void m201_InitPlayer3(omObjData *obj) {
    obj->trans.z = 5000.0f;
    m201_InitPlayer(obj, 2);
}

// Object function that sets up player 4 (index 3). Set by m201_OverlayMain.
void m201_InitPlayer4(omObjData *obj) {
    obj->trans.z = 5000.0f;
    m201_InitPlayer(obj, 3);
}

const char m201_longLureNodeName[] = "c000_049_long-Lure-Line";

const char m201_lureNodeName[] = "Lure-Line_2";

// Creates one player: the fisher with rod and lure, or a fish at a random spot.
void m201_InitPlayer(omObjData *obj, s32 player) {
    M201PlayerWork *data;
    s8 chr;
    s32 model;
    s32 kind;
    u32 i;
    f32 angle;
    f32 dist;
    f32 x;
    f32 z;

    chr = GwPlayer[(u16)player].chr;
    model = CharModelFileTbl[chr][0];
    kind = CharModelFileTbl[chr][2];
    obj->data = HuMemAllocTag(sizeof(M201PlayerWork), 0x7918);
    data = obj->data;
    data->playerNo = player;
    data->timer = 0;
    data->comState = 0;
    data->unk10 = 0;
    data->framesSincePress = 0;
    data->dashSpeed = 0.0f;
    if ((u16)player == m201_fisherNo) {
        obj->model[FISHER_MODEL_BODY] = ModelRead3(model | kind, 0x20689);
        HuCharTexAnimLoad(obj->model[FISHER_MODEL_BODY], 2, chr, HuCharDataIdTableGet(chr, 2, 0));
        Hu3DModelDynamicFree(obj->model[FISHER_MODEL_BODY]);
        obj->model[5] = HuSprAnimDataLoad(HuCharDataIdTableGet(chr, 2, 1));
        obj->work[0] = FISHER_WAIT;
        data->castStrength = 0.0f;
        data->lineModel = m201_CreateLineModel(0xFF, 0xFF, 0xFF);
        data->lure = NULL;
        data->comTarget = NULL;
        obj->model[FISHER_MODEL_ROD] = ModelRead3(0x220006, 0x20499);
        obj->model[FISHER_MODEL_ROD_ANIM] = ModelRead3(0x220007, 0x20499);
        obj->model[FISHER_MODEL_LURE] = ModelRead3(0x22000B, 0x21899);
        obj->model[4] = ModelRead2(9, 0x689);
        Hu3DModelHookSet(obj->model[FISHER_MODEL_ROD], obj->model[FISHER_MODEL_BODY], "item_hook");
        MotionRead(obj, FISHER_MOTION_ROD_LAND, 0x220007);
        MotionRead(obj, FISHER_MOTION_ROD_CAST, 0x220008);
        MotionRead(obj, 15, 0x220009);
        MotionRead(obj, 16, 0x22000A);
        MotionRead(obj, FISHER_MOTION_LAND, HuCharDataIdGet(chr, 0x16));
        MotionRead(obj, FISHER_MOTION_REEL, HuCharDataIdGet(chr, 0x17));
        MotionRead(obj, FISHER_MOTION_IDLE, HuCharDataIdGet(chr, 0x40));
        MotionRead(obj, FISHER_MOTION_CAST, HuCharDataIdGet(chr, 0x26));
        MotionRead(obj, FISHER_MOTION_STAND, HuCharDataIdGet(chr, 0x2A));
        MotionRead(obj, FISHER_MOTION_TURN, HuCharDataIdGet(chr, 1));
        MotionRead(obj, FISHER_MOTION_FACE_CAMERA, HuCharDataIdGet(chr, 0));
        MotionRead(obj, FISHER_MOTION_WIN, HuCharDataIdGet(chr, 0x2F));
        MotionRead(obj, FISHER_MOTION_LOSE, HuCharDataIdGet(chr, 0x36));
        Hu3DMotionCopy(obj->model[FISHER_MODEL_BODY], obj->motion[FISHER_MOTION_STAND]);
        Hu3DMotionAttrChange(obj->model[FISHER_MODEL_BODY], 2, 2);
        Hu3DModelAttrChange(obj->model[FISHER_MODEL_ROD_ANIM], MODEL_HIDDEN, MODEL_HIDDEN);
        Hu3DModelHookSet(obj->model[FISHER_MODEL_LURE], obj->model[FISHER_MODEL_ROD], m201_lureNodeNames);
        Hu3DModelAttrChange(obj->model[FISHER_MODEL_LURE], MODEL_ATTACHED, MODEL_ATTACHED);
        Hu3DModelAttrChange(obj->model[FISHER_MODEL_ROD], MODEL_ATTACHED, MODEL_ATTACHED);
        omSetTra(obj, 0.0f, 100.0f, 900.0f);
        omSetRot(obj, 0.0f, 180.0f, 0.0f);
        Hu3DModelPosSet(obj->model[4], 0.0f, 100.0f, 900.0f);
        Hu3DModelPosSet(obj->model[FISHER_MODEL_ROD], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelRotSet(obj->model[FISHER_MODEL_ROD], obj->rot.x, obj->rot.y, obj->rot.z);
        Hu3DModelPosSet(obj->model[FISHER_MODEL_ROD_ANIM], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelRotSet(obj->model[FISHER_MODEL_ROD_ANIM], obj->rot.x, obj->rot.y, obj->rot.z);
        obj->func = m201_UpdateFisher;
    } else {
        obj->model[0] = ModelRead3(m201_fishModelFiles[chr] | 0x220000, 0x1A99);
        MotionRead(obj, 0, m201_fishModelFiles[chr] | 0x220000);
        MotionRead(obj, 1, 0x220014);
        Hu3DMotionCopy(obj->model[0], obj->motion[0]);
        Hu3DMotionAttrChange(obj->model[0], 2, 2);
        omSetSca(obj, 1.0f, 1.0f, 1.0f);
        omSetSca(obj, 1.5f, 1.5f, 1.5f);
        // Pick random positions until one is at least 405 units from every fish placed so far.
        do {
            angle = (rand8() * rand8()) % 360;
            dist = (rand8() * rand8()) % 595;
            x = sindf(angle) * dist;
            z = cosdf(angle) * dist;
            for (i = 0; i < m201_fishPlaced; i++) {
                dist = HuSqrtf((m201_fishObjs[i]->trans.x - x) * (m201_fishObjs[i]->trans.x - x) + (m201_fishObjs[i]->trans.z - z) * (m201_fishObjs[i]->trans.z - z));
                if (dist < 405.0f) {
                    break;
                }
            }
        } while (i != m201_fishPlaced);
        omSetTra(obj, x, FISH_Y, z);
        m201_fishPlaced++;
        obj->rot.y = (rand8() * rand8()) % 360;
        data->comPrevAngle = data->comAngle = (rand8() * rand8()) % 360;
        data->comTimer = 0;
        obj->work[0] = FISH_SWIM;
        obj->func = m201_UpdateFish;
    }
}

// Fisher update: aim, cast, reel in and land a catch.
void m201_UpdateFisher(omObjData *obj) {
    s8 stickX;
    s8 stickY;
    u16 button;
    Vec pos;
    M201PlayerWork *data;
    M201LureWork *lureWork;
    HmfModel *m;
    u32 flags;
    s8 x;
    s8 y;
    u16 pad;
    f32 angle;
    f32 a;
    f32 r;
    f32 dist;

    flags = obj->signals;
    data = obj->data;
    pad = GwPlayer[data->playerNo].pad;
    if (GwPlayer[data->playerNo].stat & 1) { // Computer player.
        m201_GetFisherComInput(obj, &stickX, &stickY, &button);
    } else {
        stickX = HuPadStkX[pad];
        stickY = HuPadStkY[pad];
        button = HuPadBtnDown[pad];
    }
    if ((MgFlowStateGet() & 0xFF) != STAGE_PLAY) { // Ignore input outside of play.
        stickY = 0;
        stickX = 0;
        button = 0;
    }
    y = stickY;
    x = stickX;
    angle = atan2df(y, x);
    switch (obj->work[0]) {
        case FISHER_WAIT: // No aim yet: wait for the stick to move.
            if (x != 0 || y != 0) {
                obj->rot.y = angle + 270.0f;
                if (obj->rot.y >= 360.0f) {
                    obj->rot.y -= 360.0f;
                }
                // The fisher can only turn 45 degrees to either side.
                if (obj->rot.y < 135.0f) {
                    obj->rot.y = 135.0f;
                }
                if (obj->rot.y > 225.0f) {
                    obj->rot.y = 225.0f;
                }
                Hu3DModelRotSet(obj->model[FISHER_MODEL_ROD_ANIM], 0.0f, obj->rot.y, 0.0f);
                Hu3DModelRotSet(obj->model[FISHER_MODEL_LURE], 0.0f, obj->rot.y, 0.0f);
                data->castStrength = m201_GetStickStrength(x, y);
                if ((MgFlowStateGet() & 0xFF) != STAGE_PLAY) {
                    obj->work[0] = FISHER_WAIT;
                } else {
                    obj->work[0] = FISHER_AIM;
                }
            }
            break;
        case FISHER_AIM: // Aiming: A starts the cast.
            if (x != 0 || y != 0) {
                obj->rot.y = angle + 270.0f;
                if (obj->rot.y >= 360.0f) {
                    obj->rot.y -= 360.0f;
                }
                if (obj->rot.y < 135.0f) {
                    obj->rot.y = 135.0f;
                }
                if (obj->rot.y > 225.0f) {
                    obj->rot.y = 225.0f;
                }
                Hu3DModelRotSet(obj->model[FISHER_MODEL_ROD_ANIM], 0.0f, obj->rot.y, 0.0f);
                Hu3DModelRotSet(obj->model[FISHER_MODEL_LURE], 0.0f, obj->rot.y, 0.0f);
                data->castStrength = m201_GetStickStrength(x, y);
            }
            if ((MgFlowStateGet() & 0xFF) != STAGE_PLAY) {
                obj->work[0] = FISHER_WAIT;
            } else if (button & A_BUTTON) {
                if ((MgFlowStateGet() & 0xFF) != STAGE_PLAY) {
                    obj->work[0] = FISHER_WAIT;
                } else {
                    obj->work[0] = FISHER_CAST;
                    Hu3DModelAttrChange(obj->model[FISHER_MODEL_ROD], MODEL_ATTACHED, 0);
                    Hu3DModelAttrChange(obj->model[FISHER_MODEL_ROD], MODEL_HIDDEN, MODEL_HIDDEN);
                    Hu3DModelAttrChange(obj->model[FISHER_MODEL_ROD_ANIM], MODEL_HIDDEN, 0);
                    Hu3DMotionCopy(obj->model[FISHER_MODEL_BODY], obj->motion[FISHER_MOTION_CAST]);
                    Hu3DMotionCopy(obj->model[FISHER_MODEL_ROD_ANIM], obj->motion[FISHER_MOTION_ROD_CAST]);
                    data->timer = 5;
                }
            }
            break;
        case FISHER_CAST: // Casting: after a short delay, create the lure and launch it.
            if (--data->timer == 0) {
                if ((MgFlowStateGet() & 0xFF) != STAGE_PLAY) {
                    obj->work[0] = FISHER_WAIT;
                    Hu3DModelAttrChange(obj->model[FISHER_MODEL_ROD], MODEL_ATTACHED, MODEL_ATTACHED);
                    Hu3DModelAttrChange(obj->model[FISHER_MODEL_ROD], MODEL_HIDDEN, 0);
                    Hu3DModelAttrChange(obj->model[FISHER_MODEL_ROD_ANIM], MODEL_HIDDEN, MODEL_HIDDEN);
                    Hu3DMotionCopy(obj->model[FISHER_MODEL_BODY], obj->motion[FISHER_MOTION_IDLE]);
                    Hu3DMotionAttrChange(obj->model[FISHER_MODEL_BODY], 3, 3);
                } else {
                    obj->work[0] = FISHER_FLYING;
                    Hu3DMotionCopy(obj->model[FISHER_MODEL_BODY], obj->motion[FISHER_MOTION_IDLE]);
                    Hu3DMotionAttrChange(obj->model[FISHER_MODEL_BODY], 3, 3);
                    Hu3DMotionSpeedSet(obj->model[FISHER_MODEL_BODY], 1.0f);
                    Hu3DMotionSpeedSet(obj->model[FISHER_MODEL_ROD_ANIM], 1.0f);
                    Hu3DModelAttrChange(obj->model[FISHER_MODEL_LURE], MODEL_ATTACHED, 0);
                    if (data->lure != NULL) {
                        omDelObj(data->lure);
                    }
                    data->lure = omAddObj(0x14, 1, 0, -1, m201_UpdateLure);
                    data->lure->model[0] = obj->model[FISHER_MODEL_LURE];
                    data->lure->data = HuMemAllocTag(0x1D4, 0x7918);
                    lureWork = data->lure->data;
                    data->lure->work[0] = LURE_FLYING;
                    data->lure->work[1] = 0;
                    lureWork->liftSoundDone = 0;
                    lureWork->caughtFish = NULL;
                    lureWork->resistance = 0;
                    lureWork->splashDone = 0;
                    lureWork->fisherNo = data->playerNo;
                    // A stronger stick push casts farther. Casting to the side is shorter.
                    lureWork->launchSpeed = -((data->castStrength / 70.0f) * 85.0f) - 15.0f;
                    angle = obj->rot.y;
                    if (angle > 180.0f) {
                        angle -= 360.0f;
                    }
                    angle = fabs(angle);
                    lureWork->launchSpeed *= fabs(sindf(angle - 90.0f));
                    lureWork->launchAngle = 45.0f;
                    lureWork->time = 0.0f;
                    lureWork->rodTip.y = ROD_TIP_Y;
                    lureWork->rodTip.x = sindf(obj->rot.y - 6.0f) * 140.0f + obj->trans.x;
                    lureWork->rodTip.z = cosdf(obj->rot.y - 6.0f) * 140.0f + obj->trans.z;
                    lureWork->rotX = 75.0f;
                    lureWork->rotY = obj->rot.y;
                    lureWork->rotZ = 0.0f;
                    lureWork->unk24 = 0;
                    lureWork->pointCount = 0;
                    lureWork->lineModel = data->lineModel;
                    lureWork->reelSound = HuAudFXPlay(0x302);
                    lureWork->hitSound = -1;
                    omSetTra(data->lure, lureWork->rodTip.x, lureWork->rodTip.y, lureWork->rodTip.z);
                    omSetRot(data->lure, lureWork->rotX, lureWork->rotY, lureWork->rotZ);
                    Hu3DModelPosSet(data->lure->model[0], lureWork->rodTip.x, lureWork->rodTip.y, lureWork->rodTip.z);
                    Hu3DModelRotSet(data->lure->model[0], lureWork->rotX, lureWork->rotY, lureWork->rotZ);
                }
            }
            break;
        case FISHER_FLYING: // Lure in the air: wait for it to land.
            if (flags & SIGNAL_HIT) {
                obj->signals &= ~SIGNAL_HIT;
                Hu3DMotionShiftSet(m201_fisherObj->model[FISHER_MODEL_BODY], HmfModelData[m201_fisherObj->motion[FISHER_MOTION_REEL]].motionNo, 0, 6, 2);
                obj->work[0] = FISHER_REEL;
            }
            break;
        case FISHER_REEL: // Reeling in: the fisher can still turn, which moves the rod tip.
            lureWork = data->lure->data;
            if (flags & SIGNAL_DONE) { // The lure is back at the rod.
                obj->signals &= ~SIGNAL_DONE;
                if (data->lure->work[1] == 1) { // Something was caught.
                    omSetObjFlagBit((s32)lureWork->caughtFish, SIGNAL_DONE);
                    obj->work[0] = FISHER_LAND;
                    Hu3DModelAttrChange(obj->model[FISHER_MODEL_ROD], MODEL_ATTACHED, 0);
                    Hu3DModelAttrChange(obj->model[FISHER_MODEL_ROD], MODEL_HIDDEN, MODEL_HIDDEN);
                    Hu3DModelAttrChange(obj->model[FISHER_MODEL_ROD_ANIM], MODEL_HIDDEN, 0);
                    Hu3DMotionCopy(obj->model[FISHER_MODEL_BODY], obj->motion[FISHER_MOTION_LAND]);
                    Hu3DMotionCopy(obj->model[FISHER_MODEL_ROD_ANIM], obj->motion[FISHER_MOTION_ROD_LAND]);
                    Hu3DModelAttrChange(obj->model[FISHER_MODEL_LURE], MODEL_ATTACHED, MODEL_ATTACHED);
                } else {
                    obj->work[0] = FISHER_WAIT;
                    Hu3DModelAttrChange(obj->model[FISHER_MODEL_ROD], MODEL_ATTACHED, MODEL_ATTACHED);
                    Hu3DModelAttrChange(obj->model[FISHER_MODEL_ROD], MODEL_HIDDEN, 0);
                    Hu3DModelAttrChange(obj->model[FISHER_MODEL_ROD_ANIM], MODEL_HIDDEN, MODEL_HIDDEN);
                    Hu3DMotionCopy(obj->model[FISHER_MODEL_BODY], obj->motion[FISHER_MOTION_IDLE]);
                    Hu3DMotionAttrChange(obj->model[FISHER_MODEL_BODY], 3, 3);
                    Hu3DModelAttrChange(obj->model[FISHER_MODEL_LURE], MODEL_ATTACHED, MODEL_ATTACHED);
                    data->comTarget = NULL;
                }
                omDelObj(data->lure);
                data->lure = NULL;
            } else if (lureWork->isLifting == 0 && (x != 0 || y != 0)) {
                r = angle + 270.0f;
                if (r >= 360.0f) {
                    r -= 360.0f;
                }
                if (r < 135.0f) {
                    r = 135.0f;
                }
                if (r > 225.0f) {
                    r = 225.0f;
                }
                if (r != obj->rot.y) {
                    obj->rot.y = r;
                    pos.y = ROD_TIP_Y;
                    pos.x = sindf(obj->rot.y - 6.0f) * 140.0f + obj->trans.x;
                    pos.z = cosdf(obj->rot.y - 6.0f) * 140.0f + obj->trans.z;
                    dist = HuSqrtf((pos.x - data->lure->trans.x) * (pos.x - data->lure->trans.x) + (pos.y - data->lure->trans.y) * (pos.y - data->lure->trans.y) + (pos.z - data->lure->trans.z) * (pos.z - data->lure->trans.z));
                    lureWork->rodTip = pos;
                    Hu3DModelRotSet(obj->model[FISHER_MODEL_ROD_ANIM], 0.0f, obj->rot.y, 0.0f);
                    // Turning toward the lure shortens the distance, so add the difference as
                    // slack.
                    if (dist < lureWork->distance) {
                        lureWork->lineLength = lureWork->distance - dist + lureWork->lineLength;
                    }
                    lureWork->distance = dist;
                }
            }
            break;
        case FISHER_LAND: // Landing a catch: wait for the animation to end.
            if (Hu3DMotionData[HmfModelData[obj->model[FISHER_MODEL_BODY]].motionNo].unk02 <= HmfModelData[obj->model[FISHER_MODEL_BODY]].motionTime) {
                obj->work[0] = FISHER_WAIT;
                Hu3DModelAttrChange(obj->model[FISHER_MODEL_ROD], MODEL_ATTACHED, MODEL_ATTACHED);
                Hu3DModelAttrChange(obj->model[FISHER_MODEL_ROD], MODEL_HIDDEN, 0);
                Hu3DModelAttrChange(obj->model[FISHER_MODEL_ROD_ANIM], MODEL_HIDDEN, MODEL_HIDDEN);
                Hu3DMotionCopy(obj->model[FISHER_MODEL_BODY], obj->motion[FISHER_MOTION_IDLE]);
                Hu3DMotionAttrChange(obj->model[FISHER_MODEL_BODY], 3, 3);
                data->comTarget = NULL;
            }
            break;
    }
}

// Computer fisher: fills in the stick and button values a player would give.
// Harder levels aim more accurately and cast sooner.
void m201_GetFisherComInput(omObjData *obj, s8 *stickX, s8 *stickY, u16 *button) {
    M201PlayerWork *data;
    omObjData *target;
    f32 offset;
    f32 angle;
    f32 dist;
    f32 x;
    f32 y;
    u16 delay;

    *stickY = 0;
    *stickX = 0;
    *button = 0;
    data = obj->data;
    offset = 0.0f;
    switch (GwPlayer[data->playerNo].cpu_difficulty) {
        case 0:
            if ((u8)(rand8() % 10) < 8) {
                offset = (u8)(rand8() % 31) - 15;
            }
            delay = (u8)(rand8() % 45) + 20;
            break;
        case 1:
            if ((u8)(rand8() % 10) < 5) {
                offset = (u8)(rand8() % 21) - 10;
            }
            delay = (u8)(rand8() % 30) + 15;
            break;
        case 2:
            if ((u8)(rand8() % 10) < 3) {
                offset = (u8)(rand8() % 11) - 5;
            }
            delay = (u8)(rand8() % 15) + 10;
            break;
        case 3:
            if ((u8)(rand8() % 10) == 0) {
                offset = (u8)(rand8() % 11) - 5;
            }
            delay = (u8)(rand8() % 10) + 10;
            break;
    }
    switch (obj->work[0]) {
        case FISHER_WAIT: // Choose a target and turn toward it.
            target = data->comTarget;
            if (target != NULL) {
                angle = atan2df(target->trans.x - obj->trans.x, target->trans.z - obj->trans.z) + data->comAimError;
                dist = HuSqrtf((target->trans.x - obj->trans.x) * (target->trans.x - obj->trans.x) + (target->trans.z - obj->trans.z) * (target->trans.z - obj->trans.z)) / 15.0f;
                x = -sindf(angle) * dist;
                y = cosdf(angle) * dist;
                *stickX = x;
                *stickY = y;
                data->comCastDelay = delay;
            } else {
                data->comTarget = m201_PickComTarget();
                data->comAimError = offset;
            }
            break;
        case FISHER_AIM: // Follow the target, then cast when the delay runs out.
            target = data->comTarget;
            if (target == NULL) {
                data->comTarget = m201_PickComTarget();
                data->comAimError = offset;
            } else {
                angle = atan2df(target->trans.x - obj->trans.x, target->trans.z - obj->trans.z) + data->comAimError;
                dist = HuSqrtf((target->trans.x - obj->trans.x) * (target->trans.x - obj->trans.x) + (target->trans.z - obj->trans.z) * (target->trans.z - obj->trans.z)) / 15.0f;
                x = -sindf(angle) * dist;
                y = cosdf(angle) * dist;
                if (--data->comCastDelay == 0) {
                    *button |= A_BUTTON;
                } else {
                    *stickX = x;
                    *stickY = y;
                }
            }
            break;
        case FISHER_REEL: // Keep turning toward the target while reeling.
            target = data->comTarget;
            angle = atan2df(target->trans.x - obj->trans.x, target->trans.z - obj->trans.z);
            dist = HuSqrtf((target->trans.x - obj->trans.x) * (target->trans.x - obj->trans.x) + (target->trans.z - obj->trans.z) * (target->trans.z - obj->trans.z)) / 15.0f;
            x = -sindf(angle) * dist;
            y = cosdf(angle) * dist;
            *stickX = x;
            *stickY = y;
            break;
        case FISHER_CAST:
        case FISHER_FLYING:
        case FISHER_LAND:
            break;
    }
}

// Picks a random fish that is still free, or NULL if there is none.
omObjData *m201_PickComTarget(void) {
    omObjData *list[3];
    omObjData *obj;
    s32 count;
    s32 i;

    count = 0;
    for (i = 0; i < FISH_COUNT; i++) {
        obj = m201_fishObjs[i];
        if (obj->work[0] == FISH_OUT || obj->work[0] == FISH_THROWN || obj->work[0] == FISH_HOOKED) {
            continue;
        }
        list[count++] = obj;
    }
    if (count == 0) {
        return NULL;
    }
    if (count == 1) {
        return list[0];
    }
    return list[rand8() % count];
}

// Lure update: flies through the air, sinks, then is reeled back in.
void m201_UpdateLure(omObjData *obj) {
    M201LureWork *work = obj->data;
    M201PlayerWork *data;
    omObjData *fish;
    Vec pos;
    Vec rot;
    f32 angle;
    f32 r;
    f32 height;
    f32 speed;
    f32 x;
    f32 y;
    f32 z;

    switch (obj->work[0]) {
        case LURE_FLYING: // In the air: move along an arc.
            y = sindf(work->launchAngle) * work->launchSpeed;
            speed = -work->launchSpeed * cosdf(work->launchAngle);
            x = sindf(obj->rot.y) * speed;
            z = cosdf(obj->rot.y) * speed;
            y = y * work->time + work->time * work->time * 4.9f;
            y = work->rodTip.y - y;
            work->time += 1.0f;
            // First contact with the water.
            if (obj->trans.y <= WATER_SURFACE_Y && work->splashDone == 0) {
                work->splashDone = 1;
                pos.x = obj->trans.x;
                pos.y = WATER_SURFACE_Y;
                pos.z = obj->trans.z;
                rot.x = rot.y = rot.z = 0.0f;
                m201_CreateEffect(NULL, EFFECT_SPLASH, &pos, &rot);
                work->hitSound = HuAudFXPlayPlayerChecked(0x300, work->fisherNo);
                HuAudFXStop(work->reelSound);
                omVibrate(work->fisherNo, 2, 3, 10);
            }
            if (y <= -210.0f) { // Reached full depth: start reeling.
                y = -210.0f;
                work->isLifting = 0;
                obj->work[0] = LURE_REELING;
                omSetObjFlagBit((s32)m201_fisherObj, SIGNAL_HIT);
                work->slack = 0.0f;
                work->reelSound = HuAudFXPlay(0x303);
            }
            omSetTra(obj, x + obj->trans.x, y, z + obj->trans.z);
            work->distance = HuSqrtf((work->rodTip.x - obj->trans.x) * (work->rodTip.x - obj->trans.x) + (work->rodTip.y - obj->trans.y) * (work->rodTip.y - obj->trans.y) + (work->rodTip.z - obj->trans.z) * (work->rodTip.z - obj->trans.z));
            if (y <= -ROD_TIP_Y) {
                work->lineLength = work->distance + 5.0f;
            } else {
                work->lineLength = work->distance + 3.0f;
            }
            m201_UpdateLinePoints(obj, work->distance, work->rodTip.x, work->rodTip.y, work->rodTip.z, obj->trans.x, obj->trans.y, obj->trans.z);
            m201_UpdateLureVolume(obj, 111.0f);
            break;
        case LURE_REELING: // Reeling in.
            // Reel in 21 units per frame, reduced when the hooked fish resists.
            work->lineLength -= 21.0f - work->resistance * 21.0f;
            if (work->isLifting == 0) {
                fish = m201_FindFishOnLure(obj);
                if (fish != NULL && obj->work[1] == 0) {
                    obj->work[1] = 1;
                    omSetObjFlagBit((s32)fish, SIGNAL_HIT);
                    work->caughtFish = fish;
                    obj->trans.y = -140.0f;
                    data = fish->data;
                    work->hitSound = HuAudFXPlayPlayerChecked(0x301, work->fisherNo);
                    omVibrate(data->playerNo, 2, 2, 20);
                    omVibrate(work->fisherNo, 2, 2, 20);
                }
            }
            if (work->lineLength < work->distance) {
                work->distance -= work->distance - work->lineLength;
                if (work->distance > fabs(ROD_TIP_Y - obj->trans.y)) {
                    // Shorten the line at the current depth, so the lure is dragged toward the rod.
                    height = __builtin_fabsf(work->rodTip.y - obj->trans.y);
                    r = HuSqrtf(__builtin_fabsf(work->distance * work->distance - height * height));
                    angle = atan2df(obj->trans.x - work->rodTip.x, -(obj->trans.z - work->rodTip.z));
                    omSetTra(obj, sindf(angle) * r + work->rodTip.x, obj->trans.y, work->rodTip.z - cosdf(angle) * r);
                    obj->rot.y = 180.0f - angle;
                    work->lineLength = work->distance;
                    if (work->slack < 5.0f) {
                        work->slack += 0.5f;
                    }
                } else {
                    // The lure is directly below the rod: lift it straight up.
                    work->isLifting = 1;
                    if (work->liftSoundDone == 0 && work->caughtFish != NULL) {
                        work->liftSoundDone = 1;
                        HuAudFXPlayPlayerChecked(0x304, work->fisherNo);
                    }
                    work->slack = 0.0f;
                    obj->rot.y = m201_fisherObj->rot.y;
                    if (work->distance < 0.0f) { // Fully reeled in: tell the fisher.
                        omSetObjFlagBit((s32)m201_fisherObj, SIGNAL_DONE);
                        omSetTra(obj, work->rodTip.x, work->rodTip.y, work->rodTip.z);
                        HuAudFXStop(work->reelSound);
                    } else {
                        omSetTra(obj, work->rodTip.x, ROD_TIP_Y - work->distance, work->rodTip.z);
                        omSetRot(obj, 160.0f, obj->rot.y, 0.0f);
                    }
                }
            }
            m201_UpdateLinePoints(obj, work->lineLength + work->slack, work->rodTip.x, work->rodTip.y, work->rodTip.z, obj->trans.x, obj->trans.y, obj->trans.z);
            m201_UpdateLureVolume(obj, 104.0f);
            break;
    }
    m201_DrawLine(work->lineModel, work->points, work->pointCount);
}

// Returns the first free fish within about 93 units of the lure, or 0.
omObjData *m201_FindFishOnLure(omObjData *obj) {
    omObjData *fish;
    float dxSq;
    f32 dx;
    f32 dz;
    s32 i;
    if ((MgFlowStateGet() & 0xFF) != STAGE_PLAY) {
        return 0;
    }
    for (i = 0; i < FISH_COUNT; i++) {
        fish = m201_fishObjs[i];
        if (fish->work[0] < FISH_OUT) {
            dx = obj->trans.x - fish->trans.x;
            dxSq = dx * dx;
            dz = obj->trans.z - fish->trans.z;
            if (HuSqrtf(dxSq + (dz * dz)) < HuSqrtf(8725.0f)) {
                return fish;
            }
        }
    }

    return 0;
}

// Fish player update: swim, dash, struggle on the hook, and be thrown clear.
void m201_UpdateFish(omObjData *obj) {
    Vec pos;
    Vec rot;
    s8 stickX;
    s8 stickY;
    u16 button;
    M201PlayerWork *data = obj->data;
    M201LureWork *lureWork;
    omObjData *lure;
    u16 pad = GwPlayer[data->playerNo].pad;
    u32 flags;
    f32 angle;
    f32 diff;

    if (GwPlayer[data->playerNo].stat & 1) { // Computer player.
        m201_GetFishComInput(obj, &stickX, &stickY, &button);
    } else {
        stickX = HuPadStkX[pad];
        stickY = HuPadStkY[pad];
        button = HuPadBtnDown[pad];
    }
    if ((MgFlowStateGet() & 0xFF) != STAGE_PLAY) { // Ignore input outside of play.
        stickY = 0;
        stickX = 0;
        button = 0;
    }
    flags = obj->signals;
    if (flags & SIGNAL_HIT) { // Just hooked.
        obj->signals = flags & ~SIGNAL_HIT;
        obj->work[0] = FISH_HOOKED;
        data->comTimer = 0;
        data->comButton = 0;
        Hu3DMotionCopy(obj->model[0], obj->motion[1]);
        Hu3DMotionAttrChange(obj->model[0], 2, 2);
    }
    switch (obj->work[0]) {
        case FISH_SWIM: // Swimming: turn up to 4 degrees per frame. A starts a dash.
            if ((stickX != 0) | (stickY != 0)) {
                angle = atan2df(stickX, -stickY);
                if (angle < 0.0f) {
                    angle += 360.0f;
                }
                if (obj->rot.y != angle) {
                    diff = angle - obj->rot.y;
                    if (diff < 0.0f) {
                        diff += 360.0f;
                    }
                    if (diff < 180.0f) {
                        if (diff > 4.0f) {
                            obj->rot.y += 4.0f;
                        } else {
                            obj->rot.y += diff;
                        }
                    } else {
                        if (360.0f - diff > 4.0f) {
                            obj->rot.y -= 4.0f;
                        } else {
                            obj->rot.y -= 360.0f - diff;
                        }
                    }
                    if (obj->rot.y < 0.0f) {
                        obj->rot.y += 360.0f;
                    }
                    if (obj->rot.y >= 360.0f) {
                        obj->rot.y -= 360.0f;
                    }
                }
            }
            m201_MoveFish(obj);
            if (button & A_BUTTON) {
                obj->work[0] = FISH_DASH;
                data->dashSpeed = 20.0f;
                angle = obj->rot.y + 180.0f;
                pos.x = sindf(angle) * 80.0f;
                pos.y = 0.0f;
                pos.z = cosdf(angle) * 80.0f;
                rot.x = rot.z = 0.0f;
                rot.y = obj->rot.y + 180.0f;
                m201_CreateEffect(obj, EFFECT_DASH_TRAIL, &pos, &rot);
                CharFXPlayPlayer(0x306, data->playerNo);
            }
            data->framesSincePress = 1000;
            break;
        case FISH_DASH: // Dashing: slow down until the dash ends.
            m201_MoveFish(obj);
            data->dashSpeed *= 0.85f;
            if (data->dashSpeed < 2.0f) {
                obj->work[0] = FISH_SWIM;
                data->dashSpeed = 0.0f;
            }
            break;
        case FISH_OUT: // Out of the game.
            break;
        case FISH_HOOKED: // On the hook.
            if (flags & SIGNAL_DONE) { // Pulled all the way in: count the catch.
                obj->signals &= ~SIGNAL_DONE;
                obj->work[0] = FISH_THROWN;
                m201_caughtCount++;
                data->thrownAngle = atan2df(obj->trans.x - m201_fisherObj->trans.x, obj->trans.z - m201_fisherObj->trans.z) + 180.0f;
                data->thrownSpeedY = 50.0f;
                HuAudFXPlay(GwPlayer[data->playerNo].chr + 0x287);
                omVibrate(data->playerNo, 10, 0, 10);
            } else {
                lure = ((M201PlayerWork *)m201_fisherObj->data)->lure;
                lureWork = lure->data;
                if (lureWork != NULL) {
                    // Pressing A quickly slows the reel. The fewer frames between presses, the
                    // stronger the effect.
                    if (button & A_BUTTON) {
                        if (data->framesSincePress < 2) {
                            lureWork->resistance = 0.5f;
                        } else if (data->framesSincePress < 3) {
                            lureWork->resistance = 0.3f;
                        } else if (data->framesSincePress < 4) {
                            lureWork->resistance = 0.1f;
                        }
                        data->framesSincePress = 0;
                    } else {
                        data->framesSincePress++;
                    }
                }
                if (lure != NULL) {
                    if (lureWork->isLifting == 0) {
                        omSetTra(obj, sindf(lure->rot.y) * 40.0f + lure->trans.x, lure->trans.y - 60.0f, cosdf(lure->rot.y) * 40.0f + lure->trans.z);
                    } else {
                        omSetTra(obj, sindf(lure->rot.y) * 40.0f + lure->trans.x, lure->trans.y - 100.0f, cosdf(lure->rot.y) * 40.0f + lure->trans.z);
                    }
                }
            }
            break;
        case FISH_THROWN: // Thrown behind the fisher until it is out of view.
            obj->trans.x += sindf(data->thrownAngle) * 35.0f;
            obj->trans.z += cosdf(data->thrownAngle) * 35.0f;
            obj->trans.y += data->thrownSpeedY;
            data->thrownSpeedY -= 5.0f;
            if (data->thrownSpeedY < -600.0f) {
                obj->work[0] = FISH_OUT;
            }
            break;
    }
}

// Computer fish: fills in the stick and button values a player would give.
// While swimming it rests, or turns to a random direction and dashes. On the hook it presses A,
// with timing that depends on the difficulty.
void m201_GetFishComInput(omObjData *obj, s8 *stickX, s8 *stickY, u16 *button) {
    M201PlayerWork *data;
    u8 level;

    *stickX = 0;
    *stickY = 0;
    *button = 0;
    if (obj->work[0] != FISH_DASH) {
        data = obj->data;
        if (obj->work[0] != FISH_HOOKED) {
            switch (data->comState) {
                case 0: // Decide what to do next.
                    if (rand8() < 4) {
                        data->comState = 1;
                        data->timer = (u8)(rand8() % 25) + 5;
                    } else {
                        data->comState = 2;
                        if ((u8)(rand8() % 10) < 7) {
                            data->comPrevAngle = data->comAngle = (rand8() * rand8()) % 360;
                        }
                    }
                    break;
                case 1: // Rest.
                    if (data->timer == 0) {
                        data->comState = 0;
                    } else {
                        data->timer--;
                    }
                    break;
                case 2: // Turn, then dash.
                    if (obj->rot.y == data->comAngle || obj->rot.y == data->comPrevAngle) {
                        *button |= A_BUTTON;
                        data->comState = 0;
                    } else {
                        *stickX = sindf(data->comAngle) * 60.0f;
                        *stickY = -cosdf(data->comAngle) * 60.0f;
                        data->comPrevAngle = obj->rot.y;
                    }
                    break;
            }
        } else if (data->comTimer == 0) { // On the hook.
            *button |= data->comButton;
            level = GwPlayer[data->playerNo].cpu_difficulty;
            data->comButton = 0;
            switch (level) {
                case 0:
                    data->comTimer = 3;
                    if ((u8)(rand8() % 10) < 4) {
                        data->comButton = A_BUTTON;
                    }
                    break;
                case 1:
                    data->comTimer = rand8() % 2 + 2;
                    if ((u8)(rand8() % 10) < 8) {
                        data->comButton = A_BUTTON;
                    }
                    break;
                case 2:
                    data->comTimer = (u8)(rand8() % 4);
                    if ((u8)(rand8() % 10) < 5) {
                        data->comButton = A_BUTTON;
                    }
                    break;
                case 3:
                    data->comTimer = rand8() % 2;
                    if ((u8)(rand8() % 10) < 8) {
                        data->comButton = A_BUTTON;
                    }
                    break;
            }
        }
    }
}

// Victory jump of a fish that survived, then back to swimming.
void m201_UpdateVictoryJump(omObjData *obj) {
    M201PlayerWork *data = obj->data;
    Vec pos;
    Vec rot;

    switch (obj->work[0]) {
        case FISH_JUMP_TURN: // Point upward.
            obj->rot.x -= 15.0f;
            if (obj->rot.x == -90.0f) {
                obj->work[0] = FISH_JUMP_RISE;
            }
            break;
        case FISH_JUMP_RISE: // Rise out of the water.
            obj->trans.y += data->jumpSpeedY;
            data->jumpSpeedY -= 4.2f;
            if (obj->trans.y >= WATER_SURFACE_Y && data->jumpSplashDone == 0) {
                pos.x = obj->trans.x;
                pos.y = WATER_SURFACE_Y;
                pos.z = obj->trans.z;
                rot.x = rot.y = rot.z = 0.0f;
                m201_CreateEffect(NULL, EFFECT_SPLASH, &pos, &rot);
                HuAudFXPlay(0x30F);
                data->jumpSplashDone = 1;
            }
            if (data->jumpSpeedY < 0.0f) {
                obj->work[0] = FISH_JUMP_FALL;
            }
            break;
        case FISH_JUMP_FALL: // Turn over and fall.
            obj->trans.y += data->jumpSpeedY;
            data->jumpSpeedY -= 4.2f;
            obj->rot.x += 30.0f;
            if (obj->rot.x > 90.0f) {
                obj->rot.x = 90.0f;
            }
            if (obj->trans.y <= WATER_SURFACE_Y) {
                obj->work[0] = FISH_JUMP_DIVE;
                pos.x = obj->trans.x;
                pos.y = WATER_SURFACE_Y;
                pos.z = obj->trans.z;
                rot.x = rot.y = rot.z = 0.0f;
                m201_CreateEffect(NULL, EFFECT_SPLASH, &pos, &rot);
                HuAudFXPlay(0x30F);
            }
            break;
        case FISH_JUMP_DIVE: // Sink back to swimming depth.
            obj->trans.y += data->jumpSpeedY;
            data->jumpSpeedY -= 4.2f;
            obj->rot.x -= 20.0f;
            if (obj->rot.x < 0.0f) {
                obj->rot.x = 0.0f;
            }
            if (obj->trans.y <= FISH_Y) {
                obj->trans.y = FISH_Y;
                obj->work[0] = FISH_SWIM;
                obj->rot.x = 0.0f;
                obj->func = m201_UpdateFish;
            }
            break;
    }
}

// After play ends, a surviving fish turns toward the center and swims there.
// It stops within 300 units of it, or behind a fish that has already stopped.
void m201_UpdateSwimToCenter(omObjData *obj) {
    f32 angle;
    f32 x;
    f32 z;
    f32 d;
    f32 diff;
    f32 step;
    f32 vx;
    f32 vz;
    s32 i;
    s32 hit;
    s32 near;

    angle = atan2df(-obj->trans.x, -obj->trans.z);
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    if (angle >= 360.0f) {
        angle -= 360.0f;
    }
    if (angle != obj->rot.y) {
        if (obj->rot.y != angle) {
            diff = angle - obj->rot.y;
            if (diff < 0.0f) {
                diff += 360.0f;
            }
            if (diff < 180.0f) {
                if (diff > 4.0f) {
                    obj->rot.y += 4.0f;
                } else {
                    obj->rot.y += diff;
                }
            } else {
                if (360.0f - diff > 4.0f) {
                    obj->rot.y -= 4.0f;
                } else {
                    obj->rot.y -= 360.0f - diff;
                }
            }
            if (obj->rot.y < 0.0f) {
                obj->rot.y += 360.0f;
            }
            if (obj->rot.y >= 360.0f) {
                obj->rot.y -= 360.0f;
            }
        }
    } else {
        vx = sindf(angle) * 20.0f;
        vz = cosdf(angle) * 20.0f;
        x = vx + obj->trans.x;
        z = vz + obj->trans.z;
        hit = 0;
        for (i = 0; i < FISH_COUNT; i++) {
            if (obj != m201_fishObjs[i] && obj->work[0] != FISH_OUT) {
                d = HuSqrtf((m201_fishObjs[i]->trans.x - x) * (m201_fishObjs[i]->trans.x - x) + (m201_fishObjs[i]->trans.z - z) * (m201_fishObjs[i]->trans.z - z));
                if (d < 270.0f) {
                    x -= sindf(obj->rot.y) * (270.0f - d);
                    z -= cosdf(obj->rot.y) * (270.0f - d);
                    if (m201_fishObjs[i]->work[3] == 1) {
                        hit = 1;
                    }
                    break;
                }
            }
        }
        omSetTra(obj, x, obj->trans.y, z);
        near = HuSqrtf(obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z) < 300.0f;
        if (near | hit) {
            obj->func = NULL;
            obj->work[3] = 1;
        }
    }
}

// Returns how far the stick is pushed, limited to 70.
f32 m201_GetStickStrength(s8 x, s8 y) {
    f32 fx;
    f32 fy;
    f32 angle;
    f32 mag;

    if ((x == 0) & (y == 0)) {
        return 0.0f;
    }
    fy = y;
    fx = x;
    angle = atan2df(fy, fx);
    mag = fabs(fx * cosdf(angle)) + fabs(fy * sindf(angle));
    if (mag > 70.0f) {
        mag = 70.0f;
    }
    return mag;
}

// Intro: the camera starts close to one fish, then moves back to the full view.
// Step 1 sets up a jump, but the fish is never switched to m201_UpdateVictoryJump, so it does not
// jump. Step 2 is never used.
void m201_ExecIntro(omObjData *obj) {
    omObjData *fish;
    M201PlayerWork *work;

    switch (m201_introStep) {
        case 0:
            WipeCreateIn(0xFF, 16);
            m201_introFish = fish = m201_GetFishNearestCenter();
            m201_cameraTemp.center.x = fish->trans.x;
            m201_cameraTemp.center.y = fish->trans.y;
            m201_cameraTemp.center.z = fish->trans.z;
            m201_cameraTemp.rot = m201_cameraMain.rot;
            m201_cameraTemp.rot.x = 328.0f;
            m201_cameraTemp.zoom = 1250.0f;
            m201_CreateCameraMove(&m201_cameraTemp, &m201_cameraMain, 37);
            m201_introStep = 1;
            break;
        case 1:
            if (WipeStatGet() == 0) {
                work = m201_introFish->data;
                work->jumpSpeedY = 60.0f;
                work->jumpSplashDone = 0;
                m201_introStep = 3;
                HuAudFXPlay(0x305);
            }
            break;
        case 2:
            if (m201_introFish->work[0] == FISH_SWIM) {
                m201_introStep = 3;
            }
            break;
        case 3:
            m201_cameraObj->work[1] = 1;
            if (m201_cameraObj->work[0] == 0) {
                Hu3DMotionShiftSet(m201_fisherObj->model[FISHER_MODEL_BODY], HmfModelData[m201_fisherObj->motion[FISHER_MOTION_IDLE]].motionNo, 0, 30, 3);
                omDelObj(m201_cameraObj);
                m201_cameraObj = NULL;
                omDelObj(m201_introObj);
                MgFlowStateSet(STAGE_START);
            }
            break;
    }
}

// Ending when all three fish were caught: the fisher celebrates and gets 10 bonus coins.
void m201_ExecFisherWin(omObjData *obj) {
    M201PlayerWork *data;
    Vec pos;
    s16 effect;
    s32 i;

    switch (obj->work[1]) {
        case 0: // Wait for the fisher to be idle.
            if (m201_fisherObj->work[0] == FISHER_WAIT) {
                obj->work[1] = 1;
            }
            break;
        case 1: // Hide the rod and lure behind a burst of particles.
            Hu3DModelAttrChange(m201_fisherObj->model[FISHER_MODEL_ROD], MODEL_ATTACHED, 0);
            Hu3DModelAttrChange(m201_fisherObj->model[FISHER_MODEL_LURE], MODEL_ATTACHED, 0);
            Hu3DModelAttrChange(m201_fisherObj->model[FISHER_MODEL_ROD_ANIM], MODEL_ATTACHED, 0);
            Hu3DModelAttrChange(m201_fisherObj->model[FISHER_MODEL_ROD], MODEL_HIDDEN, MODEL_HIDDEN);
            Hu3DModelAttrChange(m201_fisherObj->model[FISHER_MODEL_LURE], MODEL_HIDDEN, MODEL_HIDDEN);
            for (i = 0; i < 6; i++) {
                pos.y = 240.0f - i * 17.0f;
                pos.x = sindf(m201_fisherObj->rot.y - 6.0f + (u8)(rand8() % 13) - 6.0f) * (140.0f - i * 17.0f) + m201_fisherObj->trans.x;
                pos.z = cosdf(m201_fisherObj->rot.y - 6.0f + (u8)(rand8() % 13) - 6.0f) * (140.0f - i * 17.0f) + m201_fisherObj->trans.z;
                effect = HuParticleEmitterCreate(0x85, 0x2A9);
                HuParticleEmitterPosSet(effect, pos.x, pos.y, pos.z);
                HuParticleEmitterTimerSet(effect, 0x10);
            }
            obj->work[1] = 2;
            Hu3DMotionShiftSet(m201_fisherObj->model[FISHER_MODEL_BODY], HmfModelData[m201_fisherObj->motion[FISHER_MOTION_TURN]].motionNo, 0, 6, 2);
            break;
        case 2: // Turn the fisher to face the camera.
            m201_fisherTurn = -m201_fisherObj->rot.y;
            if (m201_fisherTurn < 0.0f) {
                m201_fisherTurn += 360.0f;
            }
            if (m201_fisherTurn < 180.0f) {
                if (m201_fisherTurn > 5.0f) {
                    m201_fisherObj->rot.y += 5.0f;
                } else {
                    m201_fisherObj->rot.y += m201_fisherTurn;
                }
            } else {
                if (360.0f - m201_fisherTurn > 5.0f) {
                    m201_fisherObj->rot.y -= 5.0f;
                } else {
                    m201_fisherObj->rot.y -= 360.0f - m201_fisherTurn;
                }
            }
            if (m201_fisherObj->rot.y >= 360.0f) {
                m201_fisherObj->rot.y -= 360.0f;
            }
            if (m201_fisherObj->rot.y < 0.0f) {
                m201_fisherObj->rot.y += 360.0f;
            }
            if (fabs(m201_fisherObj->rot.y) < 0.0001f) {
                m201_fisherObj->rot.y = 0.0f;
                Hu3DMotionShiftSet(m201_fisherObj->model[FISHER_MODEL_BODY], HmfModelData[m201_fisherObj->motion[FISHER_MOTION_FACE_CAMERA]].motionNo, 0, 6, 2);
                obj->work[1] = 3;
            }
            break;
        case 3: // Move the camera to the fisher.
            m201_CreateCameraMove(&m201_cameraMain, &m201_cameraFisher, 16);
            m201_cameraObj->work[1] = 1;
            m201_cameraObj->work[2] = 0;
            obj->work[1] = 4;
            break;
        case 4: // Play the winning animation and record the winner.
            if (m201_cameraObj->work[0] == 0) {
                data = m201_fisherObj->data;
                HuCharTexAnimStart(m201_fisherObj->model[FISHER_MODEL_BODY], 2, GwPlayer[data->playerNo].chr, m201_fisherObj->model[5]);
                Hu3DMotionShiftSet(m201_fisherObj->model[FISHER_MODEL_BODY], HmfModelData[m201_fisherObj->motion[FISHER_MOTION_WIN]].motionNo, 0, 8, 0);
                CharVoicePlay(CharModelFileTbl[GwPlayer[data->playerNo].chr][0] | 0x2F);
                omDelObj(m201_cameraObj);
                m201_winners[0] = data->playerNo;
                obj->work[0] = 1;
                GwPlayer[data->playerNo].bonusCoin = 10;
            }
            break;
    }
}

// Ending when at least one fish is still free: all three fish players win 10 bonus coins.
void m201_ExecFishWin(omObjData *obj) {
    Vec pos;
    f32 min[2];
    f32 max[2];
    M201PlayerWork *data;
    omObjData *lure;
    M201LureWork *lureWork;
    omObjData *fish;
    s32 i;
    s32 n;
    s16 id;
    f32 f;
    f32 a;

    data = m201_fisherObj->data;
    lure = data->lure;
    lureWork = NULL;
    if (lure != NULL) {
        lureWork = lure->data;
    }
    switch (obj->work[1]) {
        case 0: // If the lure is out, reel it in faster.
            if (lure != NULL) {
                if (lureWork != NULL) {
                    lureWork->resistance = -0.5f;
                }
                obj->work[1] = 1;
            } else {
                obj->work[1] = 2;
            }
            break;
        case 1: // Wait for the lure. The last fish may still be caught here.
            n = 0;
            if (m201_fisherObj->work[0] == FISHER_WAIT) {
                for (i = 0; i < FISH_COUNT; i++) {
                    fish = m201_fishObjs[i];
                    if (fish->work[0] == FISH_SWIM || fish->work[0] == FISH_THROWN || fish->work[0] == FISH_OUT) {
                        n++;
                    }
                }
                if (n == 3) {
                    if ((u16)m201_caughtCount == n) {
                        omDelObj(obj);
                        m201_endingObj = omAddObj(4, 0, 0, -1, m201_ExecFisherWin);
                        m201_endingObj->work[1] = 0;
                    } else {
                        obj->work[1] = 2;
                    }
                }
            }
            break;
        case 2: // Send the surviving fish to the center.
            m201_fishAtCenter = FISH_COUNT;
            for (i = 0; i < FISH_COUNT; i++) {
                fish = m201_fishObjs[i];
                fish->work[3] = 1;
                if (fish->work[0] == FISH_OUT || fish->work[0] == FISH_THROWN) {
                    continue;
                }
                if (HuSqrtf(fish->trans.x * fish->trans.x + fish->trans.z * fish->trans.z) < 300.0f) {
                    continue;
                }
                fish->work[3] = 0;
                m201_fishAtCenter--;
            }
            if (m201_fishAtCenter < FISH_COUNT) {
                obj->work[1] = 3;
                for (i = 0; i < FISH_COUNT; i++) {
                    fish = m201_fishObjs[i];
                    if (fish->work[0] == FISH_OUT || fish->work[0] == FISH_THROWN) {
                    } else {
                        fish->func = m201_UpdateSwimToCenter;
                    }
                }
            } else {
                obj->work[1] = 4;
            }
            break;
        case 3: // n is always 3 here, so this does not wait for the fish.
            n = 3;
            for (i = 0; i < FISH_COUNT; i++) {
                fish = m201_fishObjs[i];
                fish->work[3] = 1;
            }
            if (n == 3) {
                obj->work[1] = 4;
            }
            break;
        case 4: // Hide the rod and lure behind a burst of particles.
            Hu3DModelAttrChange(m201_fisherObj->model[FISHER_MODEL_ROD], MODEL_ATTACHED, 0);
            Hu3DModelAttrChange(m201_fisherObj->model[FISHER_MODEL_LURE], MODEL_ATTACHED, 0);
            Hu3DModelAttrChange(m201_fisherObj->model[FISHER_MODEL_ROD_ANIM], MODEL_ATTACHED, 0);
            Hu3DModelAttrChange(m201_fisherObj->model[FISHER_MODEL_ROD], MODEL_HIDDEN, MODEL_HIDDEN);
            Hu3DModelAttrChange(m201_fisherObj->model[FISHER_MODEL_LURE], MODEL_HIDDEN, MODEL_HIDDEN);
            for (i = 0; i < 6; i++) {
                f = i * 17.0f;
                pos.y = 240.0f - f;
                pos.x = sindf(m201_fisherObj->rot.y - 6.0f + (u8)(rand8() % 13) - 6.0f) * (140.0f - f) +
                        m201_fisherObj->trans.x;
                pos.z = cosdf(m201_fisherObj->rot.y - 6.0f + (u8)(rand8() % 13) - 6.0f) * (140.0f - f) +
                        m201_fisherObj->trans.z;
                id = HuParticleEmitterCreate(0x85, 0x2A9);
                HuParticleEmitterPosSet(id, pos.x, pos.y, pos.z);
                HuParticleEmitterTimerSet(id, 0x10);
            }
            obj->work[1] = 5;
            Hu3DMotionShiftSet(m201_fisherObj->model[FISHER_MODEL_BODY],
                               HmfModelData[m201_fisherObj->motion[FISHER_MOTION_TURN]].motionNo, 0, 6, 2);
            break;
        case 5: // Turn the fisher to face the camera.
            a = -m201_fisherObj->rot.y;
            if (a < 0.0f) {
                a += 360.0f;
            }
            if (a < 180.0f) {
                if (a > 5.0f) {
                    m201_fisherObj->rot.y += 5.0f;
                } else {
                    m201_fisherObj->rot.y += a;
                }
            } else {
                if (360.0f - a > 5.0f) {
                    m201_fisherObj->rot.y -= 5.0f;
                } else {
                    m201_fisherObj->rot.y -= 360.0f - a;
                }
            }
            if (m201_fisherObj->rot.y >= 360.0f) {
                m201_fisherObj->rot.y -= 360.0f;
            }
            if (m201_fisherObj->rot.y < 0.0f) {
                m201_fisherObj->rot.y += 360.0f;
            }
            if (fabs(m201_fisherObj->rot.y) < 0.0001f) {
                HuAudFXPlay(GwPlayer[data->playerNo].chr + 0x287);
                Hu3DMotionShiftSet(m201_fisherObj->model[FISHER_MODEL_BODY],
                                   HmfModelData[m201_fisherObj->motion[FISHER_MOTION_LOSE]].motionNo, 0, 6, 0);
                obj->work[1] = 6;
            }
            break;
        case 6: // Record the winners, start their jumps and frame them with the camera.
            if (Hu3DMotionData[HmfModelData[m201_fisherObj->model[FISHER_MODEL_BODY]].motionNo].unk02 <= HmfModelData[m201_fisherObj->model[FISHER_MODEL_BODY]].motionTime) {
                min[1] = min[0] = 10000.0f;
                max[1] = max[0] = -10000.0f;
                for (i = 0; i < FISH_COUNT; i++) {
                    fish = m201_fishObjs[i];
                    data = fish->data;
                    m201_winners[i] = data->playerNo;
                    GwPlayer[data->playerNo].bonusCoin = 10;
                    if (fish->work[0] == FISH_OUT || fish->work[0] == FISH_THROWN) {
                        continue;
                    }
                    {
                        data->jumpSpeedY = 60.0f;
                        data->jumpSplashDone = 0;
                        CharFXPlayPlayer(0x28F, data->playerNo);
                        fish->func = m201_UpdateVictoryJump;
                        fish->work[0] = FISH_JUMP_TURN;
                        if (fish->trans.x < min[0]) {
                            min[0] = fish->trans.x;
                        }
                        if (fish->trans.z < min[1]) {
                            min[1] = fish->trans.z;
                        }
                        if (fish->trans.x > max[0]) {
                            max[0] = fish->trans.x;
                        }
                        if (fish->trans.z > max[1]) {
                            max[1] = fish->trans.z;
                        }
                    }
                }
                m201_cameraTemp.center.x = (min[0] + max[0]) / 2.0f;
                m201_cameraTemp.center.z = (min[1] + max[1]) / 2.0f;
                m201_cameraTemp.rot.x = 318.0f;
                if (m201_cameraTemp.center.z > 0.0f) {
                    m201_cameraTemp.rot.x = 318.0f - m201_cameraTemp.center.z / 730.0f * 20.0f;
                }
                m201_cameraTemp.zoom = 1700.0f;
                m201_CreateCameraMove(&m201_cameraMain, &m201_cameraTemp, 16);
                m201_cameraObj->work[1] = 1;
                m201_cameraObj->work[2] = 1;
                m201_FlowResultType = 2;
                obj->work[0] = 1;
            }
            break;
    }
}

// Returns the fish closest to the center of the stage.
omObjData *m201_GetFishNearestCenter(void) {
    f32 nearest = 100000.0f;
    omObjData *closest = NULL;
    omObjData *obj;
    f32 dist;
    s32 i;

    for (i = 0; i < FISH_COUNT; i++) {
        obj = m201_fishObjs[i];
        dist = HuSqrtf(obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z);
        if (dist < nearest) {
            nearest = dist;
            closest = obj;
        }
    }
    return closest;
}

// Loads six copies of each of the two water effects, so they can be reused.
void m201_InitEffects(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < EFFECT_COUNT; j++) {
            m201_effectModels[i][j] = ModelRead3(m201_effectFiles[i], 0x1A9D);
            if (i == 0) {
                Hu3DModelObjAllAttrChange(m201_effectModels[0][j], 0x20000000, 0x20000000);
            }
            m201_effectObjs[j] = 0;
        }
    }
}

// Plays a water effect: type 0 is a splash, type 1 is the trail of a dash.
// It follows parent if one is given. If all six slots are in use, nothing is shown.
void m201_CreateEffect(omObjData *parent, u16 type, Vec *ofs, Vec *rot) {
    M201EffectWork *work;
    s32 i;

    for (i = 0; i < EFFECT_COUNT; i++) {
        if (m201_effectObjs[i] == NULL) {
            break;
        }
    }
    if (i == EFFECT_COUNT) {
        return;
    }
    m201_effectObjs[i] = omAddObj(40, 1, 0, -1, m201_effectFuncs[type]);
    m201_effectObjs[i]->data = HuMemAllocTag(sizeof(M201EffectWork), 0x7918);
    work = m201_effectObjs[i]->data;
    m201_effectObjs[i]->work[0] = i;
    Hu3DModelAttrChange(m201_effectModels[type][i], MODEL_HIDDEN, 0);
    m201_effectObjs[i]->model[0] = m201_effectModels[type][i];
    Hu3DMotionTimeSet(m201_effectObjs[i]->model[0], 0.0f);
    work->parent = parent;
    work->offset = *ofs;
    work->rot = *rot;
    if (parent == NULL) {
        omSetTra(m201_effectObjs[i], ofs->x, ofs->y, ofs->z);
    } else {
        omSetTra(m201_effectObjs[i], parent->trans.x + ofs->x, parent->trans.y + ofs->y, parent->trans.z + ofs->z);
    }
    omSetRot(m201_effectObjs[i], rot->x, rot->y, rot->z);
    Hu3DModelPosSet(m201_effectObjs[i]->model[0], m201_effectObjs[i]->trans.x, m201_effectObjs[i]->trans.y, m201_effectObjs[i]->trans.z);
    Hu3DModelRotSet(m201_effectObjs[i]->model[0], m201_effectObjs[i]->rot.x, m201_effectObjs[i]->rot.y, m201_effectObjs[i]->rot.z);
}

// Effect update: follows its parent and frees its slot when the animation ends.
void m201_UpdateSplash(omObjData *obj) {
    M201EffectWork *work = obj->data;

    if (work->parent != NULL) {
        omSetTra(obj, work->parent->trans.x + work->offset.x, work->parent->trans.y + work->offset.y, work->parent->trans.z + work->offset.z);
    }
    if (Hu3DMotionData[HmfModelData[obj->model[0]].motionNo].unk02 <= HmfModelData[obj->model[0]].motionTime) {
        Hu3DModelAttrChange(obj->model[0], MODEL_HIDDEN, MODEL_HIDDEN);
        m201_effectObjs[obj->work[0]] = NULL;
        omDelObj(obj);
    }
}

// The same as m201_UpdateSplash, used by the other effect type.
void m201_UpdateDashTrail(omObjData *obj) {
    M201EffectWork *work = obj->data;
    omObjData *target = work->parent;
    s16 model;

    if (target != NULL) {
        omSetTra(obj, target->trans.x + work->offset.x, target->trans.y + work->offset.y, target->trans.z + work->offset.z);
    }
    model = obj->model[0];
    if (HmfModelData[model].motionTime >= Hu3DMotionData[HmfModelData[model].motionNo].unk02) {
        Hu3DModelAttrChange(model, MODEL_HIDDEN, MODEL_HIDDEN);
        m201_effectObjs[obj->work[0]] = NULL;
        omDelObj(obj);
    }
}

// Finds the curve that makes the hanging line the right length.
// Starts from a guess and improves it, with the slope estimated from a second sample.
f32 m201_SolveLineCurve(f32 x) {
    f32 y;
    f32 slope;
    f32 prev;
    s32 i;

    for (i = 0;;) {
        y = m201_GetLineLengthError(x);
        if (y == 0.0f) {
            break;
        }
        slope = (m201_GetLineLengthError(x + y) - y) / y;
        if (slope < 1e-10f) {
            break;
        }
        prev = x;
        x -= y / slope;
        if (fabs((x - prev) / x) < 1e-6f) {
            break;
        }
        if (++i >= 64) {
            break;
        }
    }
    return x;
}

// Returns the length of the hanging line for curve value a, minus the length wanted.
// The line is a parabola through two fixed points, so the answer is 0 when a is right.
//
// The C below does the same thing, but it does not match: the ROM has one more nop
// after the second logf call. The normal build uses the assembly.
#ifdef NON_MATCHING
// Return how much the arc length of the parabola through the line's end points, with curvature a,
// differs from the wanted length. Called by m201_SolveLineCurve.
f32 m201_GetLineLengthError(f32 a) {
    f32 b;
    f32 t;
    f32 s;
    f32 lo;
    f32 hi;
    f32 result;

    b = (m201_lineY1 - m201_lineY0) / (m201_lineX1 - m201_lineX0) - a * (m201_lineX0 + m201_lineX1);
    t = 2.0f * a * m201_lineX0 + b;
    s = HuSqrtf(t * t + 1.0f);
    if (t + s > 0.0f) {
        lo = t * s + logf(t + s);
    } else {
        lo = t * s - 1.0f;
    }
    t = 2.0f * a * m201_lineX1 + b;
    s = HuSqrtf(t * t + 1.0f);
    if (t + s > 0.0f) {
        hi = t * s + logf(t + s);
    } else {
        hi = t * s - 1.0f;
    }
    if (a != 0.0f) {
        result = (hi - lo) / (a * 4.0f) - m201_wantedLength;
    } else {
        result = -m201_wantedLength;
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_hand_line_sinker/11A480", m201_GetLineLengthError);
#endif

// Works out the points of the fishing line between the rod tip and the lure.
// A tight line is just its two ends. A slack line is a parabola with 24 points.
void m201_UpdateLinePoints(omObjData *obj, f32 length, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1) {
    M201LureWork *work = obj->data;
    f32 dx;
    f32 dz;
    f32 tmp;
    f32 angle;
    f32 s;
    f32 c;
    f32 end;
    f32 slope;
    f32 base;
    f32 curve;
    f32 pos;
    s32 i;

    if (length < HuSqrtf((x1 - x0) * (x1 - x0) + (y1 - y0) * (y1 - y0) + (z1 - z0) * (z1 - z0)) * 1.0001f) {
        work->points[0].x = x0;
        work->points[0].y = y0;
        work->points[0].z = z0;
        work->points[1].x = x1;
        work->points[1].y = y1;
        work->points[1].z = z1;
        work->pointCount = 2;
    } else {
        if (z1 < z0) {
            tmp = x0;
            x0 = x1;
            x1 = tmp;
            tmp = y0;
            y0 = y1;
            y1 = tmp;
            tmp = z0;
            z0 = z1;
            z1 = tmp;
        }
        dx = x1 - x0;
        dz = z1 - z0;
        angle = atan2df(dx, dz);
        s = sindf(angle);
        c = cosdf(angle);
        end = dx * s + dz * c + z0;
        slope = (y0 - y1) / (z0 - end);
        base = (z0 * y1 - end * y0) / (z0 - end);
        m201_wantedLength = length * 0.00041666668f;
        m201_lineY0 = y0 * 0.00041666668f;
        m201_lineY1 = y1 * 0.00041666668f;
        m201_lineX0 = z0 * 0.00041666668f;
        m201_lineX1 = end * 0.00041666668f;
        curve = m201_SolveLineCurve(20000.0f);
        if (curve < 0.0f) {
            curve = -curve;
        }
        curve *= 0.00041666668f;
        work->points[0].x = x0;
        work->points[0].y = y0;
        work->points[0].z = z0;
        for (i = 1; i < 23; i++) {
            work->points[i].x = (x1 - x0) / 24.0f + work->points[i - 1].x;
            work->points[i].z = (z1 - z0) / 24.0f + work->points[i - 1].z;
            pos = (work->points[i].x - x0) * s + (work->points[i].z - z0) * c + z0;
            work->points[i].y = curve * (pos - z0) * (pos - end) + slope * pos + base;
        }
        work->points[i].x = x1;
        work->points[i].y = y1;
        work->points[i].z = z1;
        work->pointCount = 24;
    }
}

// Sets the sound volume from the distance between the lure and the rod: closer is louder.
void m201_UpdateLureVolume(omObjData *obj, f32 base) {
    M201LureWork *work = obj->data;
    f32 dx = obj->trans.x - work->rodTip.x;
    f32 dxsq = dx * dx;
    f32 dz = obj->trans.z - work->rodTip.z;
    f32 t;
    f32 vol;

    t = 1.0f - 2.0f * (HuSqrtf(dxsq + dz * dz) / 730.0f);
    if (t < 0.0f) {
        t = 0.0f;
    }
    vol = base + (127.0f - base) * t;
    if (vol > 127.0f) {
        vol = 127.0f;
    }
    if (work->hitSound >= 0) {
        HuAudFXVolSet(work->hitSound, (s8)vol);
    }
}

// Moves a fish forward and stops it at other fish and at the edge of the stage.
// Each fish is treated as two circles, one at the front and one at the back.
void m201_MoveFish(omObjData *obj) {
    M201PlayerWork *data = obj->data;
    f32 x;
    f32 z;
    f32 endX;
    f32 endZ;
    f32 otherX;
    f32 otherZ;
    f32 dist;
    s32 i;
    s32 j;
    s32 k;

    x = obj->trans.x + sindf(obj->rot.y) * data->dashSpeed;
    z = obj->trans.z + cosdf(obj->rot.y) * data->dashSpeed;
    for (i = 0; i < 2; i++) {
        endX = x + sindf(i * 180.0f + obj->rot.y) * 67.5f;
        endZ = z + cosdf(i * 180.0f + obj->rot.y) * 67.5f;
        for (j = 0; j < FISH_COUNT; j++) {
            if (obj != m201_fishObjs[j] && m201_fishObjs[j]->work[0] != FISH_OUT &&
                m201_fishObjs[j]->work[0] != FISH_HOOKED && m201_fishObjs[j]->work[0] != FISH_THROWN) {
                for (k = 0; k < 2; k++) {
                    otherX = m201_fishObjs[j]->trans.x + sindf(m201_fishObjs[j]->rot.y + k * 180.0f) * 67.5f;
                    otherZ = m201_fishObjs[j]->trans.z + cosdf(m201_fishObjs[j]->rot.y + k * 180.0f) * 67.5f;
                    dist = HuSqrtf((otherX - endX) * (otherX - endX) + (otherZ - endZ) * (otherZ - endZ));
                    if (dist < 135.0f) {
                        x -= sindf(i * 180.0f + obj->rot.y) * (135.0f - dist);
                        z -= cosdf(i * 180.0f + obj->rot.y) * (135.0f - dist);
                        endX = x + sindf(i * 180.0f + obj->rot.y) * 67.5f;
                        endZ = z + cosdf(i * 180.0f + obj->rot.y) * 67.5f;
                        data->dashSpeed = 0.0f;
                        break;
                    }
                }
            }
        }
        dist = HuSqrtf(endX * endX + endZ * endZ);
        if (dist > 662.5f) { // Edge of the stage.
            x -= sindf(i * 180.0f + obj->rot.y) * (dist - 662.5f);
            z -= cosdf(i * 180.0f + obj->rot.y) * (dist - 662.5f);
            data->dashSpeed = 0.0f;
            break;
        }
    }
    omSetTra(obj, x, obj->trans.y, z);
}
