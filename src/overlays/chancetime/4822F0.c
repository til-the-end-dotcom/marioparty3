#include "common.h"

extern s32 chancetime_playerReady;
extern s32 chancetime_hitDone;
extern s8 chancetime_hitReel;
extern void (*chancetime_playerFunc)();

void chancetime_PlayerHitBlock();

void chancetime_PlayerWalkIn();
typedef struct ChancetimeActor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
} ChancetimeActor;
extern ChancetimeActor chancetime_playerActor;
extern s32 chancetime_entering;

void chancetime_PlayerTurnToCamera();
extern f32 chancetime_playerX;

extern f32 chancetime_blockScale;

extern s8 chancetime_playerOrder[];
extern s16 chancetime_happyFaceAnim;

extern s16 chancetime_otherFaceAnim;

extern f32 chancetime_playerYaw;
void chancetime_BlockAppear(omObjData *);

s16 HuSprAnimDataLoad(s32);
void chancetime_PlayerIdle(void);
void chancetime_PlayerDestroy(void);
extern s32 CharModelFileTbl[][6];
extern s16 chancetime_playerFaceAnims[];

// Process: load the player who hits the blocks, the block and its effect.
void chancetime_PlayerProc(void) {
    omObjData *obj;
    s32 chr;

    obj = omAddObj(20, 6, 10, -1, NULL);
    chancetime_playerActor.obj = obj;
    chr = GwPlayer[chancetime_playerOrder[0]].chr;
    obj->model[1] = ModelRead3(CharModelFileTbl[chr][0] | CharModelFileTbl[chr][2], 0x2A9);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelPosSet(obj->model[1], 360.0f, 0.0f, -50.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, -90.0f, 0.0f);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelCameraSet(obj->model[1], 2);
    obj->model[2] = ModelRead3(9, 0x2B9);
    Hu3DModelPosSet(obj->model[2], 360.0f, -10.0f, -50.0f);
    Hu3DModelScaleSet(obj->model[2], 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelCameraSet(obj->model[2], 2);
    obj->model[3] = ModelRead3(0x1C000B, 0x2B9);
    Hu3DModelPosSet(obj->model[3], 180.0f, 220.0f, 0.0f);
    Hu3DMotionAttrChange(obj->model[3], 2, 0);
    Hu3DModelScaleSet(obj->model[3], 0.7f, 0.7f, 0.7f);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelCameraSet(obj->model[3], 2);
    obj->model[4] = ModelRead3(0x5D0008, 0x2B9);
    Hu3DModelPosSet(obj->model[4], 180.0f, 220.0f, 0.0f);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    chancetime_playerFaceAnims[0] = HuCharTexAnimLoad(obj->model[1], 2, chr, HuCharDataIdGet(chr, 0xA4));
    chancetime_playerFaceAnims[1] = HuSprAnimDataLoad(HuCharDataIdGet(chr, 0xA5));
    chancetime_playerFaceAnims[2] = HuSprAnimDataLoad(HuCharDataIdGet(chr, 0xA6));
    Hu3DModelDynamicFree(obj->model[1]);
    HuCharTexAnimStart(obj->model[1], 2, GwPlayer[chancetime_playerOrder[0]].chr, chancetime_playerFaceAnims[0]);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 47));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 54));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 54));
    MotionRead(obj, 5, HuCharDataIdGet(chr, 43));
    MotionRead(obj, 6, HuCharDataIdGet(chr, 31));
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    omPrcSetDestructor(0, chancetime_PlayerDestroy);
    chancetime_playerActor.func = chancetime_PlayerIdle;
    while (1) {
        chancetime_playerFunc(obj);
        HuPrcVSleep();
    }
}

// Do nothing.
void chancetime_PlayerIdle(void) {
}

// Do nothing.
void chancetime_PlayerDestroy(void) {
}

// Move the player in from the right.
void chancetime_PlayerWalkIn(omObjData *obj) {
    char done = 0;
    s16 shadow;
    if (1) {
        chancetime_playerX -= 25.0f;
        if (chancetime_playerX <= 180.0f) {
            chancetime_playerX = 180.0f;
            done = 1;
        }
        Hu3DModelPosSet(obj->model[1], chancetime_playerX, 0.0f, -50.0f);
        shadow = obj->model[2];
        Hu3DModelPosSet(shadow, chancetime_playerX, -10.0f, -((double)50.0f));
        if (done == 1) {
            chancetime_playerX = 360.0f;
            chancetime_playerFunc = chancetime_PlayerTurnToCamera;
        }
    }
}

// Turn the player to face the front.
void chancetime_PlayerTurnToCamera(omObjData *obj) {
    s16 done = 0;

    chancetime_playerYaw += 8.0f;
    if (chancetime_playerYaw >= 90.0f) {
        chancetime_playerYaw = 90.0f;
        done = 1;
    }
    Hu3DModelRotSet(obj->model[1], 0.0f, chancetime_playerYaw + -90.0f, 0.0f);
    if (done == 1) {
        chancetime_playerYaw = 0.0f;
        chancetime_entering = 0;
        chancetime_playerReady = done;
        Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 30, 2);
        Hu3DModelScaleSet(obj->model[3], 0.2f, 0.2f, 0.2f);
        Hu3DMotionAttrChange(obj->model[3], 2, 0);
        Hu3DMotionAttrChange(obj->model[3], 1, 1);
        Hu3DModelAttrChange(obj->model[3], 4, 0);
        Hu3DModelPosSet(obj->model[4], HmfModelData[obj->model[3]].pos.x, HmfModelData[obj->model[3]].pos.y, HmfModelData[obj->model[3]].pos.z);
        Hu3DModelAttrChange(obj->model[4], 4, 0);
        Hu3DMotionAttrChange(obj->model[4], 2, 0);
        Hu3DMotionAttrChange(obj->model[4], 1, 0);
        chancetime_playerFunc = chancetime_BlockAppear;
    }
}

// Grow the block above the player.
void chancetime_BlockAppear(omObjData *obj) {
    s32 done = 0;

    HuPrcSleep(2);
    HuAudFXPlay(0x501);
    do {
        chancetime_blockScale += 0.14f;
        if (chancetime_blockScale >= 0.7f) {
            chancetime_blockScale = 0.7f;
            done = 1;
        }
        Hu3DModelScaleSet(obj->model[3], chancetime_blockScale, chancetime_blockScale, chancetime_blockScale);
        HuPrcVSleep();
    } while (done != 1);
    chancetime_blockScale = 0.0f;
    chancetime_playerFunc = chancetime_PlayerIdle;
}

// Start the player's entrance.
void chancetime_PlayerEnter(void) {
    omObjData *obj = chancetime_playerActor.obj;

    chancetime_entering = 1;
    chancetime_playerReady = 0;
    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    chancetime_playerActor.func = chancetime_PlayerWalkIn;
}

// Returns 1 once the player has walked in and turned to the front.
s32 chancetime_PlayerReadyCheck(void) {
    return chancetime_playerReady;
}

// Have the player hit the block to stop the given reel.
void chancetime_PlayerHitStart(s8 reel) {
    chancetime_hitReel = reel;
    chancetime_playerFunc = chancetime_PlayerHitBlock;
}

// Returns 1 once the hit is over.
s32 chancetime_PlayerHitDoneCheck(void) {
    return chancetime_hitDone;
}

void chancetime_PlayerIdle(void);
void chancetime_ReelStop(s8);

// Wait for A (a computer player waits 15 to 29 frames), jump, and stop the reel.
void chancetime_PlayerHitBlock(omObjData *obj) {
    s16 player = chancetime_playerOrder[0];
    f32 frame;
    f32 zero;
    s16 hit;
    u8 pad;

    chancetime_hitDone = 0;
    do {
        if (GwPlayer[player].stat & 1) {
            HuPrcSleep((u8)(rand8() % 15) + 15);
            break;
        }
        // both arms are the same, but the check is needed to match
        if (obj->model) {
            pad = GwPlayer[player].pad;
        } else {
            pad = GwPlayer[player].pad;
        }
        if (HuPadBtnDown[pad] & 0x8000) {
            break;
        }
        HuPrcVSleep();
    } while (TRUE);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[5]].motionNo, 0, 20, 0);
    hit = 0;
    Hu3DMotionSpeedSet(obj->model[1], 3.0f);
    do {
        frame = Hu3DMotionShiftTimeGet(obj->model[1]);
        if (hit == 0) {
            if (frame >= 5.0f) {
                hit = 1;
                chancetime_ReelStop(chancetime_hitReel);
                Hu3DMotionAttrChange(obj->model[3], 2, 0);
                Hu3DMotionAttrChange(obj->model[3], 1, 0);
                Hu3DMotionTimeSet(obj->model[3], 0.0f);
                Hu3DMotionSpeedSet(obj->model[3], 1.2f);
                Hu3DModelAttrChange(obj->model[3], 4, 0);
            }
        }
        HuPrcVSleep();
    } while (frame >= 0.0f);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[6]].motionNo, 0, 20, 0);
    Hu3DMotionSpeedSet(obj->model[1], 3.0f);
    do {
        frame = Hu3DMotionShiftTimeGet(obj->model[1]);
        HuPrcVSleep();
    } while (frame >= 0.0f);
    zero = 0.0f;
    Hu3DModelPosSet(obj->model[1], 180.0f, zero, -50.0f);
    Hu3DModelPosSet(obj->model[3], 180.0f, 220.0f, zero);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 20, 2);
    Hu3DMotionSpeedSet(obj->model[1], 1.0f);
    chancetime_hitDone = 1;
    chancetime_playerFunc = chancetime_PlayerIdle;
}

// Play the player's happy reaction.
void chancetime_PlayerCheer(void) {
    omObjData *obj = chancetime_playerActor.obj;
    f32 frame;
    f32 end;

    HuAudFXPlay(0x502);
    CharFXPlay(0x274, GwPlayer[chancetime_playerOrder[0]].chr);
    HuCharTexAnimStart(obj->model[1], 2, GwPlayer[chancetime_playerOrder[0]].chr, chancetime_happyFaceAnim);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 30, 0);
    HuPrcSleep(30);
    do {
        frame = HmfModelData[obj->model[1]].motionTime;
        end = Hu3DMotionData[HmfModelData[obj->model[1]].motionNo].unk02;
        HuPrcVSleep();
    } while (frame < end);
}

// Play the player's reaction to getting one coin or no change.
void chancetime_PlayerNeutralReact(void) {
    omObjData *obj = chancetime_playerActor.obj;
    f32 frame;
    f32 end;

    HuAudFXPlay(0x503);
    CharFXPlay(0x26B, GwPlayer[chancetime_playerOrder[0]].chr);
    HuCharTexAnimStart(obj->model[1], 2, GwPlayer[chancetime_playerOrder[0]].chr, chancetime_otherFaceAnim);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[3]].motionNo, 0, 30, 0);
    HuPrcSleep(30);
    do {
        frame = HmfModelData[obj->model[1]].motionTime;
        end = Hu3DMotionData[HmfModelData[obj->model[1]].motionNo].unk02;
        HuPrcVSleep();
    } while (frame < end);
}

// Play the player's reaction to losing something.
void chancetime_PlayerSad(void) {
    omObjData *obj = chancetime_playerActor.obj;
    f32 frame;
    f32 end;

    HuAudFXPlay(0x503);
    CharFXPlay(0x26B, GwPlayer[chancetime_playerOrder[0]].chr);
    HuCharTexAnimStart(obj->model[1], 2, GwPlayer[chancetime_playerOrder[0]].chr, chancetime_otherFaceAnim);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[4]].motionNo, 0, 30, 0);
    HuPrcSleep(30);
    do {
        frame = HmfModelData[obj->model[1]].motionTime;
        end = Hu3DMotionData[HmfModelData[obj->model[1]].motionNo].unk02;
        HuPrcVSleep();
    } while (frame < end);
}
