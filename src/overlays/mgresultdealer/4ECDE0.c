#include "common.h"
#include "mgresultdealer.h"
extern u8 mgresultdealer_FadeDispF;

extern u16 mgresultdealer_GameCoins;
extern u16 mgresultdealer_Multiplier;
extern s8 mgresultdealer_PlayerNo[];
extern MgResultDealerHost mgresultdealer_ActorProc;
extern s16 mgresultdealer_PlayerMotionIds[][2];
u8 HuSprAnimDataLoad(s32);
extern s32 CharModelFileTbl[][6];


void espAttrSet(u16, u16);

void HmfModelLightSet(s16, s32);
void Hu3DCamAttach(s16, s32);

// Create the player and the other models of the scene
void mgresultdealer_ActorsCreate(void) {
    omObjData *obj;
    s16 chr;

    obj = omAddObj(0x14, 8, 5, -1, NULL);
    mgresultdealer_ActorProc.obj = obj;
    chr = GwPlayer[mgresultdealer_PlayerNo[0]].chr;
    obj->model[0] = ModelRead3(CharModelFileTbl[chr][0] | CharModelFileTbl[chr][2], 0x2A9);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    Hu3DModelCameraSet(obj->model[0], 1);
    obj->model[1] = ModelRead3(0x83, 0x2B9);
    Hu3DMotionAttrChange(obj->model[1], 2, 0);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelPosSet(obj->model[1], 0.0f, 140.0f, 0.0f);
    Hu3DModelCameraSet(obj->model[1], 2);
    obj->model[2] = ModelRead3(0x190003, 0x2B9);
    Hu3DMotionAttrChange(obj->model[2], 2, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelPosSet(obj->model[2], 0.0f, 400.0f, -35.0f);
    Hu3DModelCameraSet(obj->model[2], 2);
    obj->model[3] = ModelRead3(9, 0x2B9);
    Hu3DModelPosSet(obj->model[3], 0.0f, -5.0f, -35.0f);
    Hu3DModelScaleSet(obj->model[3], 1.0f, 1.0f, 1.0f);
    Hu3DModelCameraSet(obj->model[3], 1);
    obj->model[4] = ModelRead3(0x190006, 0x2B9);
    obj->model[5] = ModelRead3(0x190007, 0x2B9);
    obj->model[6] = ModelRead3(0x190008, 0x2B9);
    Hu3DModelCameraSet(obj->model[4], 2);
    Hu3DModelCameraSet(obj->model[5], 2);
    Hu3DModelCameraSet(obj->model[6], 2);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    Hu3DModelAttrChange(obj->model[5], 4, 4);
    Hu3DModelAttrChange(obj->model[6], 4, 4);
    mgresultdealer_PlayerMotions[0] = HuCharTexAnimLoad(obj->model[0], 2, chr, HuCharDataIdGet(chr, 0xA4));
    mgresultdealer_PlayerMotions[1] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xAA));
    mgresultdealer_PlayerMotions[2] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA5));
    mgresultdealer_PlayerMotions[3] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA6));
    Hu3DModelDynamicFree(obj->model[0]);
    HuCharTexAnimStart(obj->model[0], 2, GwPlayer[mgresultdealer_PlayerNo[0]].chr, mgresultdealer_PlayerMotions[0]);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 2, HuCharDataIdGet(chr, mgresultdealer_PlayerMotionIds[chr][1]));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 0x25));
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = -35.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    omPrcSetDestructor(0, mgresultdealer_DropStub);
    mgresultdealer_ActorProc.func = mgresultdealer_DropFall;
    while (TRUE) {
        mgresultdealer_ActorProc.func(obj);
        HuPrcVSleep();
    }
}

// Drop the hammer onto the player, if asked to
void mgresultdealer_DropFall(omObjData *obj) {
    if (mgresultdealer_DropReq == 0) {
        return;
    }
    mgresultdealer_DropPos.y -= mgresultdealer_DropSpeed;
    mgresultdealer_DropSpeed += 0.98f;
    mgresultdealer_DropRot.x += 30.0f;
    if (mgresultdealer_DropPos.y <= 180.0f) {
        Hu3DModelAttrChange(obj->model[1], 4, 0);
        mgresultdealer_DropPos.y = 180.0f;
        mgresultdealer_DropSpeed = -10.0f;
        mgresultdealer_DropLandedF = 1;
        HuAudFXPlay(0x515);
        HuAudFXPlay(0x518);
        mgresultdealer_ActorProc.func = mgresultdealer_DropBounce;
    }
    Hu3DModelPosSet(obj->model[2], mgresultdealer_DropPos.x, mgresultdealer_DropPos.y, mgresultdealer_DropPos.z);
    Hu3DModelRotSet(obj->model[2], mgresultdealer_DropRot.x, mgresultdealer_DropRot.y, mgresultdealer_DropRot.z);
}

// The hammer bounces off to one side
void mgresultdealer_DropBounce(omObjData *obj) {
    mgresultdealer_DropPos.y -= mgresultdealer_DropSpeed;
    mgresultdealer_DropSpeed += 0.98f;
    mgresultdealer_DropPos.x += 5.0f;
    mgresultdealer_DropPos.z -= 5.0f;
    mgresultdealer_DropRot.x -= 5.0f;
    mgresultdealer_DropRot.y -= 5.0f;
    if (mgresultdealer_DropPos.y <= 20.0f) {
        mgresultdealer_DropPos.y = 20.0f;
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        mgresultdealer_DropSpeed = -2.0f;
        mgresultdealer_ActorProc.func = mgresultdealer_DropSettle;
    }
    Hu3DModelPosSet(obj->model[2], mgresultdealer_DropPos.x, mgresultdealer_DropPos.y, mgresultdealer_DropPos.z);
    Hu3DModelRotSet(obj->model[2], mgresultdealer_DropRot.x, mgresultdealer_DropRot.y, mgresultdealer_DropRot.z);
}

// Let the hammer come to rest
void mgresultdealer_DropSettle(omObjData *obj) {
    mgresultdealer_DropPos.y -= mgresultdealer_DropSpeed;
    mgresultdealer_DropSpeed += 0.98f;
    if (mgresultdealer_DropPos.y <= 0.0f) {
        mgresultdealer_DropPos.y = 0.0f;
        mgresultdealer_DropReq = 0;
        mgresultdealer_ActorProc.func = mgresultdealer_DropFall;
    }
    Hu3DModelPosSet(obj->model[2], mgresultdealer_DropPos.x, mgresultdealer_DropPos.y, mgresultdealer_DropPos.z);
    Hu3DModelRotSet(obj->model[2], mgresultdealer_DropRot.x, mgresultdealer_DropRot.y, mgresultdealer_DropRot.z);
}

// Does nothing
void mgresultdealer_DropStub(void) {
}

// Put the hammer above the scene and start it falling
void mgresultdealer_DropStart(void) {
    omObjData *obj;

    obj = mgresultdealer_ActorProc.obj;
    mgresultdealer_DropReq = 1;
    mgresultdealer_DropUnused = 0;
    mgresultdealer_DropLandedF = 0;
    mgresultdealer_DropPos.x = 0.0f;
    mgresultdealer_DropPos.y = 400.0f;
    mgresultdealer_DropPos.z = -55.0f;
    mgresultdealer_DropRot.x = 160.0f;
    mgresultdealer_DropRot.y = 20.0f;
    mgresultdealer_DropRot.z = 0.0f;
    mgresultdealer_DropSpeed = 0.0f;
    Hu3DModelPosSet(obj->model[2], mgresultdealer_DropPos.x, mgresultdealer_DropPos.y, mgresultdealer_DropPos.z);
    Hu3DModelRotSet(obj->model[2], mgresultdealer_DropRot.x, mgresultdealer_DropRot.y, mgresultdealer_DropRot.z);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
}

// Return whether the hammer has hit
s8 mgresultdealer_DropLandedCheck(void) {
    return mgresultdealer_DropLandedF;
}

// Ask for the sparkles to start
void mgresultdealer_SparkStart(void) {
    mgresultdealer_ActorProc.func = mgresultdealer_SparkStartExec;
}

// Create the sparkles, then go back to waiting
void mgresultdealer_SparkStartExec(void) {
    mgresultdealer_SparkCreate();
    mgresultdealer_ActorProc.func = mgresultdealer_DropFall;
}

s16 HmfAnimRead(HmfData *, s32, char *);
void HuParticleSetup(s16, s32, s32, void (*)(s16));

// Create the four sparkle particle models
void mgresultdealer_SparkCreate(void) {
    s16 i;
    s16 model;

    for (i = 0; i < 4; i++) {
        model = ModelRead3(mgresultdealer_SparkModelFiles[i], 0x2A9);
        mgresultdealer_SparkModels[i] = model;
        HmfAnimFrameSet(HmfAnimRead(HmfModelData[model].hmf, 0xB0048, "e268p01_I8"), i * 2);
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelObjAllAttrChange(model, 0x20000, 0x20000);
        Hu3DModelRemakeStatic(model);
        Hu3DModelVtxBufferCopy(model);
        Hu3DModelDynamicFree(model);
        HuParticleSetup(model, -1, 0, mgresultdealer_SparkHook);
        Hu3DModelCameraSet(model, 2);
    }
    omAddObj(10, 10, 10, -1, (void (*)(omObjData *))mgresultdealer_SparkRestart);
}

// Restart one group of sparkles every two frames
void mgresultdealer_SparkRestart(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        if (((mgresultdealer_SparkTimer + i) & 7) == 0) {
            mgresultdealer_SparkEmit(mgresultdealer_SparkModels[i]);
        }
    }
    mgresultdealer_SparkTimer++;
}

typedef struct MgResultDealerSpark {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 scale;
    /* 0x08 */ f32 alpha;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec vel;
    /* 0x24 */ Vec rot;
} MgResultDealerSpark; // sizeof 0x30

typedef struct MgResultDealerSparkState {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 time;
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[0x52];
    /* 0x58 */ MgResultDealerSpark *sparks;
} MgResultDealerSparkState;

// Start the finished sparkles again from the top
void mgresultdealer_SparkEmit(s16 model) {
    MgResultDealerSpark *spark;
    HmfData *hmf;
    s16 num;
    s16 i;

    hmf = HmfModelData[model].hmf;
    spark = ((MgResultDealerSparkState *)HmfModelData[model].unkBC)->sparks;
    num = hmf->unk1A;
    for (i = 0; i < num; i++, spark++) {
        if (spark->pos.y <= 0.0f) {
            spark->pos.x = (100.0f - (u8)(rand8() % 200)) * 2.0f;
            spark->pos.y = 500.0f;
            spark->pos.z = (rand8() * 125 >> 5) - 500;
            spark->vel.x = ((s32)((u32)(rand8() * 5) >> 7) - 5) / 2.0f;
            spark->vel.y = 0.0f;
            spark->vel.z = ((s32)((u32)(rand8() * 5) >> 7) - 5) / 2.0f;
            spark->alpha = 3.0f;
            return;
        }
    }
}

// Particle hook: move the falling sparkles
void mgresultdealer_SparkHook(s16 modelId) {
    MgResultDealerSparkState *state;
    u16 num;
    HmfData *hmf;
    MgResultDealerSpark *spark;
    s16 i;

    hmf = HmfModelData[modelId].hmf;
    state = (MgResultDealerSparkState *)HmfModelData[modelId].unkBC;
    num = hmf->unk1A;
    if (state->time == 0) {
        state->flags &= ~4;
        spark = state->sparks;
        for (i = 0; i < (s16)num; i++, spark++) {
            spark->alpha = spark->rot.x = spark->rot.y = spark->rot.z = spark->pos.x = spark->pos.y = spark->pos.z = 0.0f;
            spark->scale = 1.0f;
        }
        state->time++;
    }
    spark = state->sparks;
    for (i = 0; i < (s16)num; i++, spark++) {
        if (spark->pos.y > 0.0f) {
            spark->pos.x += spark->vel.x;
            spark->pos.y += spark->vel.y - 8.0f;
            spark->pos.z += spark->vel.z;
        } else {
            spark->alpha = 0.0f;
        }
    }
}

// Give the player the winning motion
void mgresultdealer_WinMotionSet(void) {
    HuCharTexAnimStart(mgresultdealer_ActorProc.obj->model[0], 2, GwPlayer[mgresultdealer_PlayerNo[0]].chr, mgresultdealer_WinMotionNo);
}

// Give the player the losing motion
void mgresultdealer_LoseMotionSet(void) {
    HuCharTexAnimStart(mgresultdealer_ActorProc.obj->model[0], 2, GwPlayer[mgresultdealer_PlayerNo[0]].chr, mgresultdealer_LoseMotionNo);
}
