#include "common.h"
#include "dorrieDip.h"

typedef struct DorrieDipBowserWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 fallSpeed;
    /* 0x10 */ f32 rotY;
    /* 0x14 */ s32 flags;
    /* 0x18 */ f32 shadowScale;
    /* 0x1C */ f32 shadowY;
} DorrieDipBowserWork;

extern omObjData *dorrieDip_BowserObj;

extern s32 dorrieDip_SparkleFlags;

void dorrieDip_ItemsDrop(void);

void dorrieDip_DipProc(void);

void dorrieDip_CameraZoomProc(void);

void dorrieDip_DropProc(void);

void dorrieDip_BowserReactProc(void);

void dorrieDip_TimeUpProc(void);

void dorrieDip_WaitButtonProc(void);

void dorrieDip_TimerProc(void);

void dorrieDip_ResultProc(void);

void dorrieDip_ItemFlyProc(void);

void dorrieDip_SparkleProc(void);

void HuSprResKillAll(void);

typedef struct DorrieDipSpraysWork {
    /* 0x00 */ f32 x[6];
    /* 0x18 */ f32 y[6];
    /* 0x30 */ f32 z[6];
    /* 0x48 */ f32 scaleX[6];
    /* 0x60 */ s32 flags[6];
} DorrieDipSpraysWork;

typedef struct DorrieDipRaftsWork {
    /* 0x00 */ u32 flags[6];
    /* 0x18 */ f32 angle[6];
    /* 0x30 */ f32 speed[6];
} DorrieDipRaftsWork;
extern omObjData *dorrieDip_SpraysObj;
extern omObjData *dorrieDip_RaftsObj;
extern f32 dorrieDip_WaterHeight;

extern s32 dorrieDip_BowserRaft;
void dorrieDip_BowserUpdate(omObjData *);

typedef struct DorrieDipItemsWork {
    /* 0x00 */ f32 x[5];
    /* 0x14 */ f32 y[5];
    /* 0x28 */ f32 z[5];
    /* 0x3C */ f32 fallSpeed[5];
    /* 0x50 */ f32 shadowScale[5];
    /* 0x64 */ f32 shadowY[5];
    /* 0x78 */ f32 bobAngle[5];
    /* 0x8C */ f32 bobY[5];
    /* 0xA0 */ u32 flags[5];
    /* 0xB4 */ s32 raft[5];
} DorrieDipItemsWork; // sizeof 0xC8
extern omObjData *dorrieDip_ItemsObj;

extern s32 dorrieDip_PlayerNo;
void dorrieDip_CharaInit(omObjData *obj, s32 player);

extern omObjData *dorrieDip_DorrieObj;
typedef struct DorrieDipFlagsWork {
    /* 0x00 */ u32 flags;
} DorrieDipFlagsWork;

s32 omCameraViewAdd(void);
extern s32 dorrieDip_Camera;

void Hu3DMotionObjMtxGet(s16, s16, char *, f32 (*)[4]);
void HuMtxTransF(f32 (*)[4], f32, f32, f32);
void Hu3DMtxRotApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxScaleApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxCat(f32 (*)[4], f32 (*)[4], f32 (*)[4]);

extern f32 dorrieDip_BobAngle;

extern s32 dorrieDip_GrabbedRaft;
void dorrieDip_DorrieUpdate(omObjData *);

typedef struct DorrieDipCharaWork {
    /* 0x00 */ char unk00[0x3C];
    /* 0x3C */ f32 rotY;
    /* 0x40 */ char unk40[0x10];
    /* 0x50 */ u16 status;
    /* 0x52 */ char unk52[5];
    /* 0x57 */ s8 pad;
    /* 0x58 */ char unk58;
    /* 0x59 */ s8 player;
    /* 0x5A */ char unk5A[2];
    /* 0x5C */ s32 action;
    /* 0x60 */ s32 unk60;
} DorrieDipCharaWork;
extern u8 dorrieDip_TurnState;
extern s32 dorrieDip_DipStartedF;
void dorrieDip_CpuInput(void);
void MgPlayerMain(omObjData *);

extern f32 D_800EB774_minigame;
extern u16 D_800EBE28_minigame;
extern u8 D_800EBEB0_minigame[];
extern s16 D_800EC280_minigame;
// MgFlowData: byte 0 state, byte 1 type of start and finish messages, byte 6 result type.
extern u8 dorrieDip_FlowData[];
void Hu3DGridHitListInit(void *, s32);
void MgPhysicsInit(void);
void MgFlowInit(void *);
void dorrieDip_CameraInit(f32, f32, f32, f32, f32, f32, f32);
void dorrieDip_GameMain(omObjData *);
void dorrieDip_RaftsCreate(void);
void dorrieDip_DorrieCreate(void);
void dorrieDip_CharaCreate(s32);
void dorrieDip_ItemsCreate(void);
void dorrieDip_BowserCreate(void);
void dorrieDip_LakeCreate(void);
void dorrieDip_PuffsCreate(void);
void dorrieDip_SparklesCreate(void);
void dorrieDip_SparkleStart(void);
void dorrieDip_CpuChoose(void);
void dorrieDip_SpraysCreate(void);

extern s32 dorrieDip_RaftItems[];
extern omObjData *dorrieDip_LakeObj;
void CharVoicePlay(s32);
s32 MgPlayerMotionForce(omObjData *, u16);
void dorrieDip_RaftsUpdate(omObjData *);
void dorrieDip_RaftVanish(s32);

extern s16 dorrieDip_ItemSprite;
void *HuMemAllocTag(s32 size, s16 tag);
void MgFlowStateSet(s32);

void HuParticleEmitterPosSet(s16, f32, f32, f32);

typedef struct DorrieDipCpuPlan {
    /* 0x00 */ s32 timer;
    /* 0x04 */ s32 raft;
    /* 0x08 */ s32 step;
} DorrieDipCpuPlan;
extern u16 D_800A11DC_main[];
extern DorrieDipCpuPlan dorrieDip_CpuPlan;

// Set up the managers, camera, objects and the player.
void dorrieDip_OvlEntry(void) {
    omObjData *obj;

    omInitObjMan(30, 10);
    Hu3DAnimInit(16);
    Hu3DGridHitListInit(D_800EBEB0_minigame, 0x40);
    HmfSprInit(0x40);
    omSysObjInit();
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutView);
    omSetStatBit(obj, 0xA0);
    dorrieDip_CameraInit(500.0f, 345.0f, 0.0f, 0.0f, 0.0f, 190.0f, 0.0f);
    omOutView(obj);
    Hu3DBGColorSet(0, 0, 0);
    MgFlowInit(dorrieDip_FlowData);
    D_800EBE28_minigame = 0;
    D_800EC280_minigame = 0;
    MgPhysicsInit();
    D_800EB774_minigame = 1.0f;
    WipeCreateIn(0xFF, 16);
    dorrieDip_LakeCreate();
    omAddObj(80, 0, 0, -1, dorrieDip_GameMain);
    dorrieDip_RaftsCreate();
    dorrieDip_DorrieCreate();
    omAddObj(4, 10, 60, -1, (void (*)(omObjData *))dorrieDip_CharaCreate);
    dorrieDip_ItemsCreate();
    dorrieDip_BowserCreate();
    dorrieDip_PuffsCreate();
    dorrieDip_SparklesCreate();
    dorrieDip_SparkleStart();
    dorrieDip_CpuChoose();
    dorrieDip_SpraysCreate();
    dorrieDip_TurnState = DIP_TURN_WAITING;
}

// Set up the view and camera.
void dorrieDip_CameraInit(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    omCameraInit(1);
    dorrieDip_Camera = omCameraViewAdd();
    ScissorSet((u8)dorrieDip_Camera, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet((u8)dorrieDip_Camera, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
    Hu3DCamSetPerspective((s16)dorrieDip_Camera, 41.5f, 80.0f, 8000.0f);
}

extern u16 D_800D530C_main;
extern s8 dorrieDip_FlowResultType;
extern s32 dorrieDip_NextSoundA;
extern s32 dorrieDip_NextSoundB;
extern s32 dorrieDip_RaftItems[6];
void HuAudFXStopAll(void);
u8 MgFlowUpdate(omObjData *);
u16 MgFlowTimeGet(void);
void dorrieDip_OvlExit(void);
void dorrieDip_IntroStart(void);
void dorrieDip_CameraZoomStart(void);
void dorrieDip_DropStart(void);
void dorrieDip_BowserReactStart(void);
void dorrieDip_TimeUpStart(void);
void dorrieDip_WaitButtonStart(void);
void dorrieDip_TimerStart(void);
void dorrieDip_RaftVanish(s32);
void dorrieDip_ResultStart(void);
void dorrieDip_ItemFlyStart(void);

// Follow the message flow: intro, one dip, result, leave.
void dorrieDip_GameMain(omObjData *obj) {
    s32 i;

    if (D_800D530C_main != 0) {
        HuAudFXStopAll();
        HuAudSeqFadeOut(30);
        WipeCreateOut(0, 20);
    }
    switch (MgFlowUpdate(obj)) {
        case 0:
            if (MgFlowTimeGet() == 30) {
                dorrieDip_CameraZoomStart();
            }
            if (MgFlowTimeGet() == 60) {
                dorrieDip_DropStart();
            }
            if (MgFlowTimeGet() == 120) {
                dorrieDip_IntroStart();
            }
            if (dorrieDip_NextSoundA == MgFlowTimeGet()) {
                if (dorrieDip_NextSoundA == 1) {
                    HuAudSeqPlay(0x44);
                }
                HuAudFXPlay(0x4E7);
                dorrieDip_NextSoundA += 30 + (rand8() >> 3);
            }
            if (dorrieDip_NextSoundB == MgFlowTimeGet()) {
                HuAudFXPlay(0x4E8);
                dorrieDip_NextSoundB += 30 + (rand8() >> 3);
            }
            break;
        case 1:
            break;
        case 2:
            if (MgFlowTimeGet() == 0) {
                dorrieDip_TimerStart();
                dorrieDip_WaitButtonStart();
            }
            break;
        case 3:
            if (MgFlowTimeGet() == 1) {
                if (dorrieDip_TurnState == DIP_TURN_TIME_UP) {
                    dorrieDip_TimeUpStart();
                } else {
                    dorrieDip_BowserReactStart();
                    for (i = 0; i < 6; i++) {
                        if (i != dorrieDip_GrabbedRaft) {
                            dorrieDip_RaftVanish(i);
                        }
                    }
                }
                if (dorrieDip_GrabbedRaft != -1 && dorrieDip_RaftItems[dorrieDip_GrabbedRaft] != DIP_ITEM_BOWSER) {
                    dorrieDip_FlowResultType = 5;
                } else {
                    dorrieDip_FlowResultType = 7;
                }
            }
            if (MgFlowTimeGet() == 15 && dorrieDip_GrabbedRaft != -1 && dorrieDip_RaftItems[dorrieDip_GrabbedRaft] != DIP_ITEM_BOWSER) {
                dorrieDip_RaftVanish(dorrieDip_GrabbedRaft);
                dorrieDip_ItemFlyStart();
            }
            break;
        case 4:
            if (MgFlowTimeGet() == 1) {
                dorrieDip_ResultStart();
            }
            break;
        case 5:
            if (dorrieDip_GrabbedRaft != -1 && dorrieDip_RaftItems[dorrieDip_GrabbedRaft] != DIP_ITEM_BOWSER) {
                GwPlayer[dorrieDip_PlayerNo].bonusCoin = dorrieDip_RaftItems[dorrieDip_GrabbedRaft];
            } else {
                GwPlayer[dorrieDip_PlayerNo].bonusCoin = -1;
            }
            WipeCreateOut(0, 20);
            obj->func = (omObjFunc)dorrieDip_OvlExit;
            break;
    }
}

// Fade the sound out and leave.
void dorrieDip_OvlExit(void) {
    HuAudFXFadeOutAll(30);
    if (WipeStatGet() == 0) {
        HuWinAllKill();
        GMesClose();
        HuSprResKillAll();
        omOvlReturnEx(1);
    }
}

// Create the six rafts and their ripples.
void dorrieDip_RaftsCreate(void) {
    s32 attr = 0x699;
    s32 rippleAttr = 0x69D;
    omObjData *obj;
    DorrieDipRaftsWork *rafts;
    s32 i;

    obj = omAddObj(0xFA, 12, 0, -1, dorrieDip_RaftsUpdate);
    dorrieDip_RaftsObj = obj;
    rafts = obj->data = HuMemAllocTag(sizeof(DorrieDipRaftsWork), 31000);
    for (i = 0; i < 6; i++) {
        rafts->flags[i] = 0;
        rafts->angle[i] = i * 60.0f;
        rafts->speed[i] = 0.0f;
        if (i == 0) {
            obj->model[0] = ModelRead3(0x5F0002, attr);
            omSetRot(obj, 0.0f, rafts->angle[0], 0.0f);
        } else {
            obj->model[i] = Hu3DModelLink(obj->model[0]);
            Hu3DModelRotSet(obj->model[i], 0.0f, rafts->angle[i], 0.0f);
        }
    }
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            obj->model[6] = ModelRead3(0x5F000B, rippleAttr);
            Hu3DModelRotSet(obj->model[6], 0.0f, 0.0f, 0.0f);
        } else {
            obj->model[i + 6] = Hu3DModelLink(obj->model[6]);
            Hu3DModelRotSet(obj->model[i + 6], 0.0f, 0.0f, 0.0f);
        }
        Hu3DMotionAttrChange(obj->model[i + 6], 2, 2);
    }
}

// Place the rafts on the ring and turn them.
void dorrieDip_RaftsUpdate(omObjData *obj) {
    DorrieDipRaftsWork *rafts = obj->data;
    s32 i;
    f32 x;
    f32 y;
    f32 z;

    for (i = 0; i < 6; i++) {
        x = sindf(rafts->angle[i]) * 450.0f;
        y = dorrieDip_WaterHeight;
        z = cosdf(rafts->angle[i]) * 450.0f;
        if (i == 0) {
            omSetTra(obj, x, y, z);
            omSetRot(obj, 0.0f, rafts->angle[0], 0.0f);
        } else {
            Hu3DModelPosSet(obj->model[i], x, y, z);
            Hu3DModelRotSet(obj->model[i], 0.0f, rafts->angle[i], 0.0f);
        }
    }
    for (i = 0; i < 6; i++) {
        Hu3DModelPosSet(obj->model[i + 6], sindf(rafts->angle[i]) * 450.0f, 0.0f, cosdf(rafts->angle[i]) * 450.0f);
        Hu3DModelRotSet(obj->model[i + 6], 0.0f, rafts->angle[i], 0.0f);
    }
    for (i = 0; i < 6; i++) {
        if (rafts->flags[i] & DIP_RAFT_TURNING) {
            rafts->angle[i] -= rafts->speed[i];
            if (rafts->angle[i] <= 0.0f) {
                rafts->angle[i] += 360.0f;
            }
            rafts->speed[i] += 0.2f;
            if (rafts->speed[i] > 4.8f) {
                rafts->speed[i] = 4.8f;
            }
            if (rafts->speed[i] >= 4.0f && rafts->speed[i] < 4.2f) {
                Hu3DModelAttrChange(dorrieDip_RaftsObj->model[i + 6], 4, 0);
                Hu3DMotionAttrChange(dorrieDip_RaftsObj->model[i + 6], 2, 2);
            }
        }
    }
}

// Set the rafts turning.
void dorrieDip_RaftsStart(void) {
    DorrieDipRaftsWork *rafts = dorrieDip_RaftsObj->data;
    s32 i;

    for (i = 0; i < 6; i++) {
        rafts->flags[i] |= DIP_RAFT_TURNING;
    }
}

typedef struct DorrieDipHeadWork {
    /* 0x00 */ s32 flags;
    /* 0x04 */ Vec mouth;
    /* 0x10 */ s32 dipFrames;
} DorrieDipHeadWork;

// Create Dorrie.
void dorrieDip_DorrieCreate(void) {
    omObjData *obj;
    DorrieDipHeadWork *work;

    obj = omAddObj(0xFF, 1, 5, -1, dorrieDip_DorrieUpdate);
    obj->data = HuMemAllocTag(sizeof(DorrieDipHeadWork), 31000);
    dorrieDip_DorrieObj = obj;
    work = obj->data;
    obj->model[0] = ModelRead3(0x5F0005, 0x699);
    MotionRead(obj, 0, 0x5F0006);
    MotionRead(obj, 1, 0x5F0007);
    MotionRead(obj, 2, 0x5F0008);
    MotionRead(obj, 3, 0x5F0009);
    MotionRead(obj, 4, 0x5F000A);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    work->flags = 0;
    work->dipFrames = 0;
    dorrieDip_GrabbedRaft = -1;
    omSetRot(obj, 0.0f, 270.0f, 0.0f);
}

extern s16 dorrieDip_RumblePad;
void Hu3DModelHookSet(s16, s16, char *);
void dorrieDip_PartPosGet(s16, char *, s16, Vec *);
void dorrieDip_SparkleStop(void);
void dorrieDip_SprayStart(s32);

// Grab the raft under Dorrie's head; play the opening motion.
void dorrieDip_DorrieUpdate(omObjData *obj) {
    Vec pos;
    DorrieDipHeadWork *work = obj->data;
    DorrieDipRaftsWork *rafts = dorrieDip_RaftsObj->data;
    DorrieDipItemsWork *items = dorrieDip_ItemsObj->data;
    DorrieDipBowserWork *bowser = dorrieDip_BowserObj->data;
    s32 i;
    s32 slot;
    f32 frame;

    if (work->flags & DIP_DORRIE_DIPPING) {
        if (HmfModelData[obj->model[0]].unk40 == 50.0f && work->mouth.y < 20.0f && dorrieDip_GrabbedRaft == -1 && work->dipFrames < 15) {
            if (work->dipFrames == 0) {
                Hu3DMotionAttrChange(obj->model[0], 8, 8);
            }
            for (i = 0; i < 6; i++) {
                if (rafts->angle[i] >= 265.0f && rafts->angle[i] < 275.0f) {
                    dorrieDip_GrabbedRaft = i;
                    omVibrate(dorrieDip_RumblePad, 10, 0, 10);
                    break;
                }
            }
            if (dorrieDip_GrabbedRaft != -1) {
                Hu3DModelHookSet(dorrieDip_RaftsObj->model[dorrieDip_GrabbedRaft], obj->model[0], "item_hook");
                Hu3DModelAttrChange(dorrieDip_RaftsObj->model[dorrieDip_GrabbedRaft], 0x4000, 0x4000);
                Hu3DModelAttrChange(dorrieDip_RaftsObj->model[dorrieDip_GrabbedRaft + 6], 4, 4);
                rafts->flags[dorrieDip_GrabbedRaft] &= ~DIP_RAFT_TURNING;
                Hu3DMotionAttrChange(obj->model[0], 8, 0);
                if (dorrieDip_GrabbedRaft == dorrieDip_BowserRaft) {
                    bowser->flags |= DIP_BOWSER_GRABBED;
                } else {
                    slot = -1;
                    for (i = 0; i < 5; i++) {
                        if (items->raft[i] == dorrieDip_GrabbedRaft) {
                            slot = i;
                        }
                    }
                    items->flags[slot] |= DIP_ITEM_GRABBED;
                    HuAudFXPlay(0x4E6);
                }
            }
            if (++work->dipFrames == 15) {
                Hu3DMotionAttrChange(obj->model[0], 8, 0);
            }
        }
    }
    if (work->flags & DIP_DORRIE_INTRO) {
        frame = HmfModelData[obj->model[0]].unk40;
        if ((frame >= 28.0f) & (frame < 30.0f)) {
            HuAudFXPlay(0x4E3);
        }
        if (frame >= D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02) {
            work->flags &= ~DIP_DORRIE_INTRO;
            Hu3DMotionShiftSet(obj->model[0], HmfModelData[dorrieDip_DorrieObj->motion[0]].unk02, 0, 10, 0);
            Hu3DMotionAttrChange(obj->model[0], 2, 2);
        }
        if (HmfModelData[obj->model[0]].unk40 == 50.0f) {
            Hu3DMotionAttrChange(dorrieDip_LakeObj->model[1], 8, 0);
            Hu3DMotionAttrChange(dorrieDip_LakeObj->model[1], 2, 2);
            dorrieDip_SparkleStop();
            dorrieDip_RaftsStart();
            for (i = 0; i < 6; i++) {
                dorrieDip_SprayStart(i);
            }
        }
    }
    dorrieDip_PartPosGet(obj->model[0], "item_hook", (s32)HmfModelData[obj->model[0]].unk40, &pos);
    work->mouth.x = pos.x;
    work->mouth.y = pos.y;
    work->mouth.z = pos.z;
}

// Start the dip.
void dorrieDip_DipStart(void) {
    omAddPrcObj(dorrieDip_DipProc, 80, 0, 0);
}

// Dorrie dips the head once, then the flow moves on.
void dorrieDip_DipProc(void) {
    DorrieDipFlagsWork *work = dorrieDip_DorrieObj->data;

    Hu3DMotionShiftSet(dorrieDip_DorrieObj->model[0], HmfModelData[dorrieDip_DorrieObj->motion[1]].unk02, 0, 10, 0);
    work->flags |= DIP_DORRIE_DIPPING;
    while (HmfModelData[dorrieDip_DorrieObj->model[0]].unk40 < D_800CCF58_main[HmfModelData[dorrieDip_DorrieObj->model[0]].unk02].unk02) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(dorrieDip_DorrieObj->model[0], HmfModelData[dorrieDip_DorrieObj->motion[0]].unk02, 0, 10, 0);
    Hu3DMotionAttrChange(dorrieDip_DorrieObj->model[0], 2, 2);
    work->flags &= ~DIP_DORRIE_DIPPING;
    MgFlowStateSet(3);
    omDelPrcObj(NULL);
}

// Play Dorrie's opening motion.
void dorrieDip_IntroStart(void) {
    omObjData *obj = dorrieDip_DorrieObj;

    ((DorrieDipFlagsWork *)obj->data)->flags |= DIP_DORRIE_INTRO;
    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[2]].unk02, 0, 10, 0);
}

// Find the player and create the character.
void dorrieDip_CharaCreate(s32 obj) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            dorrieDip_PlayerNo = i;
            break;
        }
    }
    dorrieDip_CharaInit(obj, dorrieDip_PlayerNo);
}

typedef struct DorrieMotTbl {
    s32 v[8];
} DorrieMotTbl;
typedef struct DorrieSetupData {
    /* 0x00 */ char unk00[0x3C];
    /* 0x3C */ f32 rotY;
} DorrieSetupData;
extern s32 D_800A178C_main[][6];
extern const DorrieMotTbl dorrieDip_IdleMots;
extern const DorrieMotTbl dorrieDip_JumpMots;
extern const DorrieMotTbl dorrieDip_PoundMots;
extern const DorrieMotTbl dorrieDip_LoseMots;
extern const DorrieMotTbl dorrieDip_WinMots;
extern const DorrieMotTbl dorrieDip_LandMots;
extern const DorrieMotTbl dorrieDip_FallMots;
extern const DorrieMotTbl dorrieDip_TurnMots;
extern omObjData *D_800EC598_minigame[];
void dorrieDip_CharaUpdate(omObjData *);
void MgPlayerHitFlagSet(omObjData *, s32, s32);

// Load the character and put it on Dorrie's head.
void dorrieDip_CharaInit(omObjData *obj, s32 player) {
    DorrieMotTbl idle = dorrieDip_IdleMots;
    DorrieMotTbl jump = dorrieDip_JumpMots;
    DorrieMotTbl pound = dorrieDip_PoundMots;
    DorrieMotTbl lose = dorrieDip_LoseMots;
    DorrieMotTbl win = dorrieDip_WinMots;
    DorrieMotTbl land = dorrieDip_LandMots;
    DorrieMotTbl fall = dorrieDip_FallMots;
    DorrieMotTbl turn = dorrieDip_TurnMots;
    DorrieSetupData *data;
    s32 chr;
    s32 charData;
    s32 modelFile;

    D_800EC598_minigame[(u16)D_800EC280_minigame++] = obj;
    chr = GwPlayer[player].chr;
    charData = D_800A178C_main[chr][0];
    modelFile = D_800A178C_main[chr][3];
    MgPlayerCreate(obj, charData, modelFile, (u16)player, 0x20A99, 0x20A99);
    data = obj->data;
    obj->model[3] = ModelRead3(3, 0x6DD);
    obj->model[4] = ModelRead3(4, 0x6DD);
    obj->model[6] = ModelRead3(5, 0x6DD);
    obj->model[5] = ModelRead3(6, 0x6DD);
    obj->model[7] = ModelRead3(8, 0x6DD);
    obj->model[8] = ModelRead3(7, 0x6DD);
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, idle.v[chr]), 1, 0);
    MgPlayerMotionRegisterData(obj, 6, HuCharDataIdGet(chr, jump.v[chr]), 1, 0x13);
    MgPlayerMotionRegisterData(obj, 0x15, HuCharDataIdGet(chr, pound.v[chr]), 0, 0);
    MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, lose.v[chr]), 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, win.v[chr]), 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0x12, HuCharDataIdGet(chr, land.v[chr]), 2, 0);
    MgPlayerMotionRegisterData(obj, 8, HuCharDataIdGet(chr, fall.v[chr]), 1, 0x1D);
    MgPlayerMotionRegisterData(obj, 0x26, HuCharDataIdGet(chr, turn.v[chr]), 0, 0);
    omSetTra(obj, 50.0f, 133.0f, 0.0f);
    data->rotY = 270.0f;
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerHitFlagSet(obj, 2, 2);
    MgPlayerHitFlagSet(obj, 3, 2);
    MgPlayerHitFlagSet(obj, 4, 2);
    MgPlayerMotionSet(obj, 0);
    dorrieDip_DipStartedF = 0;
    obj->func = dorrieDip_CharaUpdate;
}

// Move the character; a ground pound starts the dip.
void dorrieDip_CharaUpdate(omObjData *obj) {
    DorrieDipCharaWork *work = obj->data;
    f32 x = obj->trans.x;
    f32 z = obj->trans.z;

    D_800CBB6E_main[work->pad] = 0;
    D_800D20A1_main[work->pad] = 0;
    if (GwPlayer[work->player].stat & 1) {
        D_800CDA7C_main[work->pad] = 0;
        D_800D5558_main[work->pad] = 0;
    }
    if ((MgFlowStateGet() & 0xFF) == 2 && (GwPlayer[work->player].stat & 1)) {
        dorrieDip_CpuInput();
    }
    MgPlayerMain(obj);
    if (work->action == 0x200) {
        dorrieDip_TurnState = DIP_TURN_POUNDED;
        if (work->action == 0x200 && work->status == 0x80 && !(dorrieDip_DipStartedF & 1)) {
            dorrieDip_DipStartedF |= 1;
            dorrieDip_DipStart();
        }
    }
    work->unk60 = 0;
    obj->trans.x = x;
    obj->trans.z = z;
}

// Start the opening camera move.
void dorrieDip_CameraZoomStart(void) {
    omAddPrcObj(dorrieDip_CameraZoomProc, 80, 0, 0);
}

// Move the camera out to the playing view.
void dorrieDip_CameraZoomProc(void) {
    s32 i;

    for (i = 0; i < 30; i++) {
        CZoom += 34.7f;
        CRot.x += -1.4466665f;
        if (CRot.x < 301.6f) {
            CRot.x = 301.6f;
        }
        Center.x += -0.09666667f;
        Center.y += -3.0466666f;
        Center.z += 2.7533333f;
        HuPrcVSleep();
    }
    CZoom = 1541.0f;
    CRot.x = 301.6f;
    Center.x = -2.9f;
    Center.y = 98.6f;
    Center.z = 82.6f;
    omDelPrcObj(NULL);
}

typedef struct DorrieDipFileTable {
    /* 0x00 */ s32 file[16];
} DorrieDipFileTable;

typedef struct DorrieDipSprModel {
    /* 0x00 */ s16 model;
    /* 0x02 */ char unk02[0x22];
} DorrieDipSprModel; // sizeof 0x24

extern u16 D_800A11D0_main[];
extern DorrieDipSprModel *D_800CBB60_main;
extern const DorrieDipFileTable dorrieDip_ItemFiles;
extern s32 dorrieDip_RaftItems[6];
void dorrieDip_ItemsUpdate(omObjData *);

// Choose Baby Bowser's raft and put an item above the other five.
void dorrieDip_ItemsCreate(void) {
    s32 unused[16];
    DorrieDipFileTable files = dorrieDip_ItemFiles;
    omObjData *obj;
    DorrieDipItemsWork *work;
    DorrieDipRaftsWork *rafts;
    void *data;
    s32 spr;
    s32 item;
    s32 i;

    obj = omAddObj(0xFE, 10, 0, -1, dorrieDip_ItemsUpdate);
    obj->data = HuMemAllocTag(sizeof(DorrieDipItemsWork), 31000);
    dorrieDip_ItemsObj = obj;
    work = obj->data;
    rafts = dorrieDip_RaftsObj->data;
    for (i = 0; i < 16; i++) {
        unused[i] = 0;
    }
    dorrieDip_BowserRaft = (u8)(rand8() % 6);
    dorrieDip_RaftItems[dorrieDip_BowserRaft] = DIP_ITEM_BOWSER;
    item = 0;
    for (i = 0; i < 6; i++) {
        if (i != dorrieDip_BowserRaft) {
            dorrieDip_RaftItems[i] = D_800A11D0_main[item];
            data = DataRead(files.file[dorrieDip_RaftItems[i]] | 0x210000);
            spr = HmfSprModelCreate(data, 0xA99, 8);
            DataClose(data);
            obj->model[item] = D_800CBB60_main[(s16)spr].model;
            Hu3DModelObjAllAttrChange(obj->model[item], 0x70000000, 0x70000000);
            work->x[item] = sindf(rafts->angle[i]) * 450.0f;
            work->y[item] = 1500.0f;
            work->z[item] = cosdf(rafts->angle[i]) * 450.0f;
            work->raft[item] = i;
            work->shadowY[item] = 30.0f;
            work->bobY[item] = 0.0f;
            work->bobAngle[item] = 0.0f;
            if (item == 0) {
                omSetTra(obj, work->x[0], work->y[0], work->z[0]);
                omSetSca(obj, 3.0f, 3.0f, 3.0f);
            } else {
                Hu3DModelPosSet(obj->model[item], work->x[item], work->y[item], work->z[item]);
                Hu3DModelScaleSet(obj->model[item], 3.0f, 3.0f, 3.0f);
            }
            work->flags[item] = 0;
            if (item == 0) {
                obj->model[5] = ModelRead3(9, 0x4A9);
            } else {
                obj->model[item + 5] = Hu3DModelLink(obj->model[5]);
            }
            item++;
        }
    }
}

// Drop, carry or float each item and its shadow.
void dorrieDip_ItemsUpdate(omObjData *obj) {
    DorrieDipItemsWork *work = obj->data;
    DorrieDipRaftsWork *rafts = dorrieDip_RaftsObj->data;
    DorrieDipHeadWork *head = dorrieDip_DorrieObj->data;
    s32 i;

    for (i = 0; i < 5; i++) {
        if (i == 0) {
            omSetTra(obj, work->x[i], work->y[i], work->z[i]);
        } else {
            Hu3DModelPosSet(obj->model[i], work->x[i], work->y[i], work->z[i]);
        }
        Hu3DModelPosSet(obj->model[i + 5], work->x[i], work->shadowY[i], work->z[i]);
        if (work->flags[i] & DIP_ITEM_GRABBED) {
            work->shadowScale[i] = 1.0f;
        } else {
            work->shadowScale[i] = (1440.0f - work->y[i]) / 1440.0f;
        }
        Hu3DModelScaleSet(obj->model[i + 5], work->shadowScale[i], 1.0f, work->shadowScale[i]);
        if (work->flags[i] & DIP_ITEM_ON_RAFT) {
            work->x[i] = sindf(rafts->angle[work->raft[i]]) * 450.0f;
            work->y[i] = dorrieDip_WaterHeight + 60.0f;
            work->z[i] = cosdf(rafts->angle[work->raft[i]]) * 450.0f;
        }
        if (work->flags[i] & DIP_ITEM_FALLING) {
            work->y[i] += work->fallSpeed[i];
            work->fallSpeed[i] -= 3.0f;
            if (work->y[i] <= 60.0f) {
                work->y[i] = 60.0f;
                work->flags[i] &= ~DIP_ITEM_FALLING;
                work->flags[i] |= DIP_ITEM_ON_RAFT;
            }
        }
        if (work->flags[i] & DIP_ITEM_GRABBED) {
            work->x[i] = head->mouth.x;
            work->y[i] = head->mouth.y + 80.0f;
            work->z[i] = head->mouth.z;
            work->shadowY[i] = head->mouth.y + 30.0f;
        }
        if (work->flags[i] & DIP_ITEM_FLYING) {
            work->y[i] = sindf(work->bobAngle[i]) * 50.0f + work->bobY[i];
            work->bobAngle[i] += 5.0f;
            if (work->bobAngle[i] >= 360.0f) {
                work->bobAngle[i] -= 360.0f;
            }
            HuParticleEmitterPosSet(dorrieDip_ItemSprite, work->x[i], work->y[i], work->z[i]);
        }
    }
}

// Start the items falling onto the rafts.
void dorrieDip_ItemsDrop(void) {
    DorrieDipItemsWork *work = dorrieDip_ItemsObj->data;
    s32 i;

    for (i = 0; i < 5; i++) {
        work->flags[i] |= DIP_ITEM_FALLING;
        work->fallSpeed[i] = 0.0f;
        work->y[i] = 1500.0f;
    }
}

// Create Baby Bowser above the chosen raft.
void dorrieDip_BowserCreate(void) {
    omObjData *obj = omAddObj(0xFE, 2, 3, -1, dorrieDip_BowserUpdate);
    DorrieDipBowserWork *work;
    DorrieDipRaftsWork *rafts;

    obj->data = HuMemAllocTag(sizeof(DorrieDipBowserWork), 0x7918);
    dorrieDip_BowserObj = obj;
    work = obj->data;
    rafts = dorrieDip_RaftsObj->data;
    obj->model[0] = ModelRead3(0xA00EE, 0x4B9);
    obj->model[1] = ModelRead3(9, 0x4A9);
    MotionRead(obj, 0, 0xA00EF);
    MotionRead(obj, 1, 0xA00F6);
    MotionRead(obj, 2, 0xA00F1);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    work->pos.x = sindf(rafts->angle[dorrieDip_BowserRaft]) * 450.0f;
    work->pos.y = 1500.0f;
    work->pos.z = cosdf(rafts->angle[dorrieDip_BowserRaft]) * 450.0f;
    work->shadowY = 30.0f;
    work->rotY = 0.0f;
    work->flags = 0;
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
}

// Drop, ride or be carried, with a shadow.
void dorrieDip_BowserUpdate(omObjData *obj) {
    DorrieDipBowserWork *work = obj->data;
    DorrieDipRaftsWork *rafts = dorrieDip_RaftsObj->data;
    DorrieDipHeadWork *head = dorrieDip_DorrieObj->data;

    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    omSetRot(obj, 0.0f, work->rotY, 0.0f);
    Hu3DModelPosSet(obj->model[1], work->pos.x, work->shadowY, work->pos.z);
    if (work->flags & DIP_BOWSER_GRABBED) {
        work->shadowScale = 1.0f;
    } else {
        work->shadowScale = (1440.0f - work->pos.y) / 1440.0f;
    }
    Hu3DModelScaleSet(obj->model[1], work->shadowScale, 1.0f, work->shadowScale);
    if (work->flags & DIP_BOWSER_ON_RAFT) {
        work->pos.x = sindf(rafts->angle[dorrieDip_BowserRaft]) * 450.0f;
        work->pos.y = 50.0f;
        work->pos.z = cosdf(rafts->angle[dorrieDip_BowserRaft]) * 450.0f;
        work->rotY = rafts->angle[dorrieDip_BowserRaft];
    }
    if (work->flags & DIP_BOWSER_FALLING) {
        work->pos.y += work->fallSpeed;
        work->fallSpeed -= 3.0f;
        work->rotY = rafts->angle[dorrieDip_BowserRaft];
        if (work->pos.y <= 60.0f) {
            work->pos.y = 60.0f;
            work->flags &= ~DIP_BOWSER_FALLING;
            work->flags |= DIP_BOWSER_ON_RAFT;
        }
    }
    if (work->flags & DIP_BOWSER_GRABBED) {
        work->pos.x = head->mouth.x;
        work->pos.y = head->mouth.y + 60.0f;
        work->pos.z = head->mouth.z;
        work->shadowY = head->mouth.y + 30.0f;
    }
}

// Start Baby Bowser falling onto the raft.
void dorrieDip_BowserDrop(void) {
    DorrieDipBowserWork *work = dorrieDip_BowserObj->data;

    work->flags |= DIP_BOWSER_FALLING;
    work->fallSpeed = 0.0f;
}

// Start the items and Baby Bowser falling.
void dorrieDip_DropStart(void) {
    omAddPrcObj(dorrieDip_DropProc, 80, 0, 0);
}

// Drop the items, then Baby Bowser.
void dorrieDip_DropProc(void) {
    dorrieDip_ItemsDrop();
    HuPrcSleep(0x1E);
    dorrieDip_BowserDrop();
    omDelPrcObj(NULL);
}

// Start Baby Bowser's reaction to the dip.
void dorrieDip_BowserReactStart(void) {
    omAddPrcObj(dorrieDip_BowserReactProc, 80, 0, 0);
}

// Laugh if picked up, else jump away off the raft.
void dorrieDip_BowserReactProc(void) {
    DorrieDipBowserWork *work = dorrieDip_BowserObj->data;
    DorrieDipRaftsWork *rafts = dorrieDip_RaftsObj->data;
    f32 radius;
    f32 speed;
    s32 falling;

    work->flags &= ~DIP_BOWSER_ON_RAFT;
    if (dorrieDip_GrabbedRaft == dorrieDip_BowserRaft) {
        while (work->rotY != 0.0f) {
            work->rotY += 9.0f;
            if (work->rotY >= 360.0f) {
                work->rotY = 0.0f;
            }
            HuPrcVSleep();
        }
        Hu3DMotionCopy(dorrieDip_BowserObj->model[0], dorrieDip_BowserObj->motion[1]);
        Hu3DMotionAttrChange(dorrieDip_BowserObj->model[0], 2, 2);
        HuAudFXPlay(0x4E2);
        omDelPrcObj(NULL);
    }
    radius = 450.0f;
    speed = 90.0f;
    falling = 0;
    work->rotY = rafts->angle[dorrieDip_BowserRaft];
    Hu3DMotionCopy(dorrieDip_BowserObj->model[0], dorrieDip_BowserObj->motion[1]);
    do {
        work->pos.x = radius * sindf(rafts->angle[dorrieDip_BowserRaft]);
        work->pos.y += speed;
        speed -= 10.0f;
        radius += 30.0f;
        if (work->pos.y < 80.0f) {
            work->pos.y = 80.0f;
            if (falling == 0) {
                falling = 1;
                Hu3DMotionCopy(dorrieDip_BowserObj->model[0], dorrieDip_BowserObj->motion[2]);
                Hu3DMotionAttrChange(dorrieDip_BowserObj->model[0], 2, 2);
            }
        }
        work->pos.z = radius * cosdf(rafts->angle[dorrieDip_BowserRaft]);
        HuPrcVSleep();
    } while (radius < 1050.0f);
    omDelPrcObj(NULL);
}

// Start the end for running out of time.
void dorrieDip_TimeUpStart(void) {
    omAddPrcObj(dorrieDip_TimeUpProc, 80, 0, 0);
}

const DorrieMotTbl dorrieDip_IdleMots = { { 0, 0, 0, 0, 0, 0, 0, 0 } };

const DorrieMotTbl dorrieDip_JumpMots = { { 4, 4, 4, 4, 4, 4, 4, 4 } };

const DorrieMotTbl dorrieDip_PoundMots = { { 31, 31, 31, 31, 31, 31, 31, 31 } };

const DorrieMotTbl dorrieDip_LoseMots = { { 54, 54, 54, 54, 54, 54, 54, 54 } };

const DorrieMotTbl dorrieDip_WinMots = { { 53, 53, 53, 53, 53, 53, 53, 53 } };

const DorrieMotTbl dorrieDip_LandMots = { { 15, 15, 15, 15, 15, 15, 15, 15 } };

const DorrieMotTbl dorrieDip_FallMots = { { 6, 6, 6, 6, 6, 6, 6, 6 } };

const DorrieMotTbl dorrieDip_TurnMots = { { 156, 156, 156, 156, 156, 156, 156, 156 } };

const DorrieDipFileTable dorrieDip_ItemFiles = { { 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60 } };

// Clear the rafts and let Baby Bowser gloat.
void dorrieDip_TimeUpProc(void) {
    DorrieDipBowserWork *work = dorrieDip_BowserObj->data;
    DorrieDipRaftsWork *rafts = dorrieDip_RaftsObj->data;
    s32 i;
    f32 speed;

    for (i = 0; i < 6; i++) {
        rafts->flags[i] &= ~DIP_RAFT_TURNING;
        Hu3DModelAttrChange(dorrieDip_RaftsObj->model[i + 6], 4, 4);
        if (i != dorrieDip_BowserRaft) {
            dorrieDip_RaftVanish(i);
        }
    }
    Hu3DMotionAttrChange(dorrieDip_LakeObj->model[1], 1, 1);
    dorrieDip_SparkleStart();
    work->flags &= ~DIP_BOWSER_ON_RAFT;
    speed = work->rotY >= 180.0 ? 9.0f : -9.0f;
    while (work->rotY != 0.0f) {
        work->rotY += speed;
        if (work->rotY >= 360.0f) {
            work->rotY = 0.0f;
        }
        if (work->rotY < 0.0f) {
            work->rotY = 0.0f;
        }
        HuPrcVSleep();
    }
    Hu3DMotionCopy(dorrieDip_BowserObj->model[0], dorrieDip_BowserObj->motion[1]);
    Hu3DMotionAttrChange(dorrieDip_BowserObj->model[0], 2, 2);
    omDelPrcObj(NULL);
}

// Start waiting for the player's A press.
void dorrieDip_WaitButtonStart(void) {
    omAddPrcObj(dorrieDip_WaitButtonProc, 80, 0, 0);
}

// Wait for the player to press A; the result is not used.
void dorrieDip_WaitButtonProc(void) {
    while (TRUE) {
        if (D_800D5558_main[dorrieDip_PlayerNo] & 0x8000) {
            break;
        }
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

// Start the countdown.
void dorrieDip_TimerStart(void) {
    omAddPrcObj(dorrieDip_TimerProc, 80, 0, 0);
}

void GMesPosSet(s16, f32, f32);

// Count 10 seconds and end the turn if there was no ground pound.
void dorrieDip_TimerProc(void) {
    s32 sec = 10;
    s32 frames = 30;

    GMesPosSet(GMesCreate(26, 10, 160, 28), 160.0f, 28.0f);
    do {
        if (--frames == 0) {
            frames = 30;
            sec--;
        }
        GMesTimerValueSet(sec);
        HuPrcVSleep();
        if ((MgFlowStateGet() & 0xFF) == 3) {
            break;
        }
    } while (sec > 0);
    if (dorrieDip_TurnState == DIP_TURN_WAITING) {
        dorrieDip_TurnState = DIP_TURN_TIME_UP;
        MgFlowStateSet(3);
    }
    GMesTimerEnd();
    omDelPrcObj(NULL);
}


typedef struct DorrieDipLakeWork {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ char unk05[3];
    /* 0x08 */ f32 unk08;
    /* 0x0C */ char unk0C[0xA8];
} DorrieDipLakeWork; // sizeof 0xB4

extern f32 dorrieDip_LakeUnused;
extern omObjData *D_800EC1C0_minigame[];
void dorrieDip_LakeUpdate(omObjData *obj);
void MgStageObjSet(u16);
void MgObjFlagSet(omObjData *, s32, f32);

// Create the lake, its effects and Dorrie's head as the floor.
void dorrieDip_LakeCreate(void) {
    omObjData *obj = omAddObj(0xFF, 4, 0, -1, dorrieDip_LakeUpdate);
    DorrieDipLakeWork *work;

    dorrieDip_LakeObj = obj;
    work = HuMemAllocTag(sizeof(DorrieDipLakeWork), 31000);
    obj->data = work;
    obj->model[0] = ModelRead(0x5F0000, 0x699);
    obj->model[1] = ModelRead(0x5F0001, 0x699);
    obj->model[2] = ModelRead(0x5F0003, 0x699);
    obj->model[3] = ModelRead(0x5F0004, 0x699);
    dorrieDip_LakeUnused = 1.0f;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    MgStageObjSet(D_800EBE28_minigame);
    D_800EC1C0_minigame[D_800EBE28_minigame++] = obj;
    memset(obj->data, 0, sizeof(DorrieDipLakeWork));
    work->unk03 = 1;
    work->unk08 = 0.5f;
    work->unk04 = 0;
    MgObjFlagSet(obj, 2, 133.0f);
    Hu3DMotionAttrChange(obj->model[1], 8, 8);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    omSetTra(obj, 0.0f, 13.0f, 0.0f);
    dorrieDip_BobAngle = 0.0f;
}


// Bob the water and the rafts.
void dorrieDip_LakeUpdate(omObjData *obj) {
    dorrieDip_WaterHeight = sindf(dorrieDip_BobAngle) * 10.0f - 10.0f;
    dorrieDip_BobAngle += 5.0f;
    if (dorrieDip_BobAngle >= 360.0f) {
        dorrieDip_BobAngle -= 360.0f;
    }
    HmfModelData[obj->model[1]].pos.y = dorrieDip_WaterHeight;
    HmfModelData[obj->model[3]].pos.y = dorrieDip_WaterHeight + 5.0f;
}

// World position of a named part of a model.
void dorrieDip_PartPosGet(s16 model, char *name, s16 part, Vec *out) {
    f32 xform[4][4];
    f32 world[4][4];
    f32 local[4][4];
    HmfModel *m;
    f32(*lp)[4];

    Hu3DMotionObjMtxGet(model, part, name, lp = local);
    m = &HmfModelData[model];
    HuMtxTransF(xform, m->pos.x, m->pos.y, m->pos.z);
    Hu3DMtxRotApply(xform, m->rot.x, m->rot.y, m->rot.z);
    Hu3DMtxScaleApply(xform, m->scale.x, m->scale.y, m->scale.z);
    Hu3DMtxCat(lp, xform, world);
    out->x = world[0][0] + world[1][0] + world[2][0] + world[3][0];
    out->y = world[0][1] + world[1][1] + world[2][1] + world[3][1];
    out->z = world[0][2] + world[1][2] + world[2][2] + world[3][2];
}

void dorrieDip_PuffsUpdate(omObjData *);
extern omObjData *dorrieDip_PuffsObj;
typedef struct DorrieDipPuffsWork {
    /* 0x00 */ f32 x[6];
    /* 0x18 */ f32 y[6];
    /* 0x30 */ f32 z[6];
    /* 0x48 */ s32 flags[6];
} DorrieDipPuffsWork;

// Create the six puffs.
void dorrieDip_PuffsCreate(void) {
    s32 attr = 0xA3D;
    omObjData *obj;
    DorrieDipPuffsWork *work;
    s32 i;

    obj = omAddObj(255, 6, 0, -1, dorrieDip_PuffsUpdate);
    dorrieDip_PuffsObj = obj;
    work = obj->data = HuMemAllocTag(0x60, 31000);
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            obj->model[0] = ModelRead3(0x5D0008, attr);
        } else {
            obj->model[i] = Hu3DModelLink(obj->model[0]);
        }
        work->flags[i] = 0;
    }
}

// Keep the puffs on the rafts and hide finished ones.
void dorrieDip_PuffsUpdate(omObjData *obj) {
    DorrieDipPuffsWork *work = obj->data;
    DorrieDipRaftsWork *rafts = dorrieDip_RaftsObj->data;
    s32 i;
    f32 x;
    f32 z;

    for (i = 0; i < 6; i++) {
        x = sindf(rafts->angle[i]) * 450.0f;
        z = cosdf(rafts->angle[i]) * 450.0f;
        work->x[i] = x;
        work->y[i] = 50.0f;
        work->z[i] = z;
        if (i == 0) {
            omSetTra(obj, work->x[i], work->y[i], work->z[i]);
            omSetRot(obj, CRot.x, 0.0f, 0.0f);
            omSetSca(obj, 1.5f, 1.5f, 1.5f);
        } else {
            Hu3DModelPosSet(obj->model[i], work->x[i], work->y[i], work->z[i]);
            Hu3DModelRotSet(obj->model[i], CRot.x, 0.0f, 0.0f);
            Hu3DModelScaleSet(obj->model[i], 1.5f, 1.5f, 1.5f);
        }
        if (work->flags[i] & 1) {
            if (D_800CCF58_main[HmfModelData[obj->model[i]].unk02].unk02 <= HmfModelData[obj->model[i]].unk40) {
                Hu3DModelAttrChange(obj->model[i], 4, 4);
                work->flags[i] &= ~1;
            }
        }
    }
}

// Remove a raft and its item in a puff.
void dorrieDip_RaftVanish(s32 index) {
    DorrieDipPuffsWork *puffs = dorrieDip_PuffsObj->data;
    DorrieDipRaftsWork *rafts = dorrieDip_RaftsObj->data;
    DorrieDipItemsWork *items = dorrieDip_ItemsObj->data;
    DorrieDipHeadWork *head = dorrieDip_DorrieObj->data;
    s32 slot;
    s32 i;
    f32 x;
    f32 z;

    Hu3DModelAttrChange(dorrieDip_RaftsObj->model[index], 4, 4);
    Hu3DModelAttrChange(dorrieDip_RaftsObj->model[index + 6], 4, 4);
    slot = -1;
    for (i = 0; i < 5; i++) {
        if (items->raft[i] == index) {
            slot = i;
        }
    }
    if (slot != -1) {
        if (index != dorrieDip_GrabbedRaft) {
            Hu3DModelAttrChange(dorrieDip_ItemsObj->model[slot], 4, 4);
        }
        Hu3DModelAttrChange(dorrieDip_ItemsObj->model[slot + 5], 4, 4);
    }
    x = sindf(rafts->angle[index]) * 450.0f;
    z = cosdf(rafts->angle[index]) * 450.0f;
    puffs->x[index] = x;
    puffs->y[index] = 50.0f;
    puffs->z[index] = z;
    if (index == dorrieDip_GrabbedRaft) {
        puffs->x[index] = head->mouth.x;
        puffs->y[index] = head->mouth.y;
        puffs->z[index] = head->mouth.z;
    }
    rafts->flags[index] &= ~DIP_RAFT_TURNING;
    puffs->flags[index] |= 1;
    Hu3DModelAttrChange(dorrieDip_PuffsObj->model[index], 4, 0);
    Hu3DMotionAttrChange(dorrieDip_LakeObj->model[1], 1, 1);
}

// Start the character's reaction.
void dorrieDip_ResultStart(void) {
    omAddPrcObj(dorrieDip_ResultProc, 80, 0, 0);
}

// The character turns and cheers or sulks.
void dorrieDip_ResultProc(void) {
    DorrieDipCharaWork *work = D_800EC598_minigame[0]->data;
    s32 i;

    MgPlayerMotionForce(D_800EC598_minigame[0], 0x26);
    for (i = 0; i < 10; i++) {
        work->rotY = i * 90.0f / 10.0f + 270.0f;
        HuPrcVSleep();
    }
    if (dorrieDip_GrabbedRaft != -1 && dorrieDip_RaftItems[dorrieDip_GrabbedRaft] != DIP_ITEM_BOWSER) {
        MgPlayerMotionForce(D_800EC598_minigame[0], 0xD);
        Hu3DMotionShiftSet(dorrieDip_DorrieObj->model[0], HmfModelData[dorrieDip_DorrieObj->motion[4]].unk02, 0, 10, 0);
        CharVoicePlay(D_800A178C_main[GwPlayer[work->player].chr][0] | 0x35);
        for (i = 0; i < 60; i++) {
            HuPrcVSleep();
        }
        HuAudFXPlay(0x4E4);
    } else {
        MgPlayerMotionForce(D_800EC598_minigame[0], 0xE);
        if (dorrieDip_GrabbedRaft == -1) {
            Hu3DMotionShiftSet(dorrieDip_DorrieObj->model[0], HmfModelData[dorrieDip_DorrieObj->motion[3]].unk02, 0, 10, 0);
        }
    }
    omDelPrcObj(NULL);
}

// Start the item's flight to the player.
void dorrieDip_ItemFlyStart(void) {
    omAddPrcObj(dorrieDip_ItemFlyProc, 80, 0, 0);
}

// The item arcs from Dorrie's mouth to the player.
void dorrieDip_ItemFlyProc(void) {
    DorrieDipItemsWork *work;
    DorrieDipHeadWork *head;
    s32 index;
    s32 i;
    f32 stepX;
    f32 stepZ;
    f32 y;
    f32 angle;

    HuAudFXPlay(0x19);
    work = dorrieDip_ItemsObj->data;
    head = dorrieDip_DorrieObj->data;
    dorrieDip_ItemSprite = HuParticleEmitterCreate(0xB0004, 0x6A9);
    index = -1;
    for (i = 0; i < 5; i++) {
        if (work->raft[i] == dorrieDip_GrabbedRaft) {
            index = i;
        }
    }
    if (index == -1) {
        osSyncPrintf("!!\n");
    }
    work->flags[index] &= ~DIP_ITEM_GRABBED;
    work->flags[index] &= ~DIP_ITEM_ON_RAFT;
    work->flags[index] |= DIP_ITEM_FLYING;
    stepX = D_800EC598_minigame[0]->trans.x - head->mouth.x;
    stepZ = D_800EC598_minigame[0]->trans.z - head->mouth.z;
    y = work->y[index];
    for (i = 0; i < 30; i++) {
        work->x[index] += stepX / 30.0f;
        angle = i * 180.0f / 30.0f;
        work->bobY[index] = sindf(angle) * 400.0f + y;
        if (angle > 90.0f) {
            if (work->bobY[index] < D_800EC598_minigame[0]->trans.y + 300.0f) {
                work->bobY[index] = D_800EC598_minigame[0]->trans.y + 300.0f;
            }
        }
        work->z[index] += stepZ / 30.0f;
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

void dorrieDip_SparklesUpdate(omObjData *);
extern omObjData *dorrieDip_SparklesObj;

// Create the water sparkles.
void dorrieDip_SparklesCreate(void) {
    s32 attr = 0x69D;
    omObjData *obj;
    s32 *flags;
    s32 i;

    obj = omAddObj(255, 9, 0, -1, dorrieDip_SparklesUpdate);
    dorrieDip_SparklesObj = obj;
    flags = obj->data = HuMemAllocTag(0x24, 31000);
    for (i = 0; i < 9; i++) {
        if (i == 0) {
            obj->model[0] = ModelRead3(0x5F000C, attr);
        } else {
            obj->model[i] = Hu3DModelLink(obj->model[0]);
        }
        flags[i] = 0;
    }
    dorrieDip_SparkleFlags = 0;
}

// Hide finished sparkles.
void dorrieDip_SparklesUpdate(omObjData *obj) {
    s32 *flags = obj->data;
    s32 i;

    for (i = 0; i < 9; i++) {
        if (flags[i] & 1) {
            if (D_800CCF58_main[HmfModelData[obj->model[i]].unk02].unk02 <= HmfModelData[obj->model[i]].unk40) {
                Hu3DModelAttrChange(obj->model[i], 4, 4);
                flags[i] &= ~1;
            }
        }
    }
}

// Start the random sparkles.
void dorrieDip_SparkleStart(void) {
    omAddPrcObj(dorrieDip_SparkleProc, 80, 0, 0);
}

// Stop the random sparkles.
void dorrieDip_SparkleStop(void) {
    dorrieDip_SparkleFlags &= ~2;
}

// Show a sparkle at a random spot now and then.
void dorrieDip_SparkleProc(void) {
    s32 *flags = dorrieDip_SparklesObj->data;
    s32 index;
    s32 i;
    s32 angle;
    s32 dist;
    f32 x;
    f32 z;

    dorrieDip_SparkleFlags |= 2;
    while (dorrieDip_SparkleFlags & 2) {
        if ((rand8() & 0xF) == 0) {
            index = -1;
            for (i = 0; i < 9; i++) {
                if (!(flags[i] & 1)) {
                    index = i;
                    break;
                }
            }
            if (index != -1) {
                flags[index] |= 1;
                angle = rand8() * 2 % 360;
                dist = rand8() * 2 % 500;
                x = dist * sindf(angle);
                z = dist * cosdf(angle);
                if (index == 0) {
                    omSetTra(dorrieDip_SparklesObj, x, 0.0f, z);
                } else {
                    Hu3DModelPosSet(dorrieDip_SparklesObj->model[index], x, 0.0f, z);
                }
                Hu3DModelAttrChange(dorrieDip_SparklesObj->model[index], 4, 0);
                Hu3DMotionTimeSet(dorrieDip_SparklesObj->model[index], 0.0f);
            }
        }
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

// Pick the raft a CPU player aims for.
void dorrieDip_CpuChoose(void) {
    s32 roll;
    s32 kind;
    s32 total;
    s32 i;
    s32 raft;

    roll = (u8)((rand8() & 0xFF) % 100);
    for (kind = 0, total = 0; kind < 5; kind++) {
        if (roll >= total && roll < total + D_800A11DC_main[kind]) {
            break;
        }
        total += D_800A11DC_main[kind];
    }
    if (kind == 5) {
        kind = 4;
    }
    raft = 0;
    for (i = 0; i < 6; i++) {
        if (dorrieDip_RaftItems[i] == kind) {
            raft = i;
        }
    }
    roll = (u8)((rand8() & 0xFF) % 100);
    switch (GwPlayer[dorrieDip_PlayerNo].cpu_difficulty) {
        case 0:
            if (roll < 20) {
                raft = dorrieDip_BowserRaft;
            }
            break;
        case 1:
            if (roll < 15) {
                raft = dorrieDip_BowserRaft;
            }
            break;
        case 2:
            if (roll < 10) {
                raft = dorrieDip_BowserRaft;
            }
            break;
        case 3:
            if (roll < 5) {
                raft = dorrieDip_BowserRaft;
            }
            break;
    }
    dorrieDip_CpuPlan.timer = 8;
    dorrieDip_CpuPlan.raft = raft;
    dorrieDip_CpuPlan.step = 0;
}

void dorrieDip_SpraysUpdate(omObjData *);
// Create the water sprays behind the rafts.
void dorrieDip_SpraysCreate(void) {
    s32 attr = 0x6BD;
    omObjData *obj;
    DorrieDipSpraysWork *work;
    s32 i;

    obj = omAddObj(255, 6, 0, -1, dorrieDip_SpraysUpdate);
    dorrieDip_SpraysObj = obj;
    work = obj->data = HuMemAllocTag(0x78, 31000);
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            obj->model[0] = ModelRead3(0x5F000D, attr);
        } else {
            obj->model[i] = Hu3DModelLink(obj->model[0]);
        }
        work->flags[i] = 0;
        work->scaleX[i] = 1.0f;
    }
}

// Keep the sprays with their rafts and shrink them as the rafts slow.
void dorrieDip_SpraysUpdate(omObjData *obj) {
    DorrieDipSpraysWork *work = obj->data;
    DorrieDipRaftsWork *rafts = dorrieDip_RaftsObj->data;
    s32 i;

    for (i = 0; i < 6; i++) {
        if (i == 0) {
            omSetTra(obj, work->x[i], work->y[i], work->z[i]);
            omSetRot(obj, 0.0f, rafts->angle[i], 0.0f);
            omSetSca(obj, work->scaleX[i], 1.0f, 1.0f);
        } else {
            Hu3DModelPosSet(obj->model[i], work->x[i], work->y[i], work->z[i]);
            Hu3DModelRotSet(obj->model[i], 0.0f, rafts->angle[i], 0.0f);
            Hu3DModelScaleSet(obj->model[i], work->scaleX[i], 1.0f, 1.0f);
        }
        if (work->flags[i] & 1) {
            work->scaleX[i] = (4.8f - rafts->speed[i]) / 4.8f;
            if (work->scaleX[i] == 0.0f) {
                Hu3DModelAttrChange(obj->model[i], 4, 4);
                work->flags[i] &= ~1;
            }
        }
        work->x[i] = sindf(rafts->angle[i]) * 450.0f;
        work->y[i] = dorrieDip_WaterHeight;
        work->z[i] = cosdf(rafts->angle[i]) * 450.0f;
    }
}

// Start one raft's spray.
void dorrieDip_SprayStart(s32 index) {
    DorrieDipSpraysWork *sprays = dorrieDip_SpraysObj->data;
    DorrieDipRaftsWork *rafts = dorrieDip_RaftsObj->data;

    sprays->flags[index] |= 1;
    sprays->x[index] = sindf(rafts->angle[index]) * 450.0f;
    sprays->y[index] = dorrieDip_WaterHeight;
    sprays->z[index] = cosdf(rafts->angle[index]) * 450.0f;
    Hu3DModelAttrChange(dorrieDip_SpraysObj->model[index], 4, 0);
    Hu3DMotionAttrChange(dorrieDip_SpraysObj->model[index], 2, 2);
}

// Jump when the chosen raft comes round, then ground pound.
void dorrieDip_CpuInput(void) {
    DorrieDipCharaWork *work = D_800EC598_minigame[0]->data;
    DorrieDipRaftsWork *rafts = dorrieDip_RaftsObj->data;

    if (dorrieDip_CpuPlan.step == 0) {
        if (rafts->angle[dorrieDip_CpuPlan.raft] >= 175.0f && rafts->angle[dorrieDip_CpuPlan.raft] < 185.0f) {
            D_800CDA7C_main[work->pad] |= 0x8000;
            D_800D5558_main[work->pad] |= 0x8000;
            dorrieDip_CpuPlan.step++;
        }
    }
    if (dorrieDip_CpuPlan.step != 0) {
        if (--dorrieDip_CpuPlan.timer == 0) {
            D_800CDA7C_main[work->pad] |= 0x2000;
            D_800D5558_main[work->pad] |= 0x2000;
        }
    }
}
