#include "common.h"
#include "overlays/minigame.h"
#include "game/data.h"
#include "game/hmfman.h"
#include "include_asm.h"

// Shared minigame code: player motion table, motion playback and squash/stretch.

typedef struct MinigameMotionChange {
    /* 0x00 */ s16 attr;
    /* 0x02 */ u16 motionNo;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 voiceNo;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ f32 unk0C;
} MinigameMotionChange;

typedef struct MinigameMotionWork {
    /* 0x00 */ char unk00[0x38];
    /* 0x38 */ f32 velY;
    /* 0x3C */ char unk3C[0x14];
    /* 0x50 */ u16 flags;
    /* 0x52 */ u8 motionLockF;
    /* 0x53 */ char unk53[6];
    /* 0x59 */ s8 player;
    /* 0x5A */ u8 voiceModelNo;
    /* 0x5B */ u8 voiceMotionNo;
    /* 0x5C */ s32 stateBits;
    /* 0x60 */ char unk60[0x2C];
    /* 0x8C */ f32 ceilingY;
    /* 0x90 */ char unk90[0x18];
    /* 0xA8 */ u16 squashTime;
    /* 0xAA */ char unkAA[2];
    /* 0xAC */ f32 squashScale;
    /* 0xB0 */ f32 squeezeScale;
    /* 0xB4 */ char unkB4[4];
    /* 0xB8 */ f32 motionLength;
    /* 0xBC */ char unkBC[2];
    /* 0xBE */ u16 blinkTime;
    /* 0xC0 */ char unkC0[2];
    /* 0xC2 */ u8 blinkFrame;
    /* 0xC3 */ char unkC3[0xD];
    /* 0xD0 */ u16 loopCount;
    /* 0xD2 */ u16 loopNum;
    /* 0xD4 */ char unkD4[2];
    /* 0xD6 */ u16 changeF;
    /* 0xD8 */ MinigameMotionChange change;
    /* 0xE8 */ func_800E1BA8_minigame_UnkE8_ObjData *unkE8;
} MinigameMotionWork;
void MgPlayerMotionTexSet(omObjData *);
f32 Hu3DMotionMaxTimeGet(s16);
void HuCharTexAnimStart(s16, s16, s16, s16);
s32 MgPlayerMotionForce(omObjData *, u16);
void MgPlayerMotionSwap(omObjData *, s32, s32);

s16 MotionModelRead(s32);
s16 HuSprAnimDataLoad(s32);

extern D_800CCF58_main_Struct *Hu3DMotionData;

// Current motion number.
s32 MgPlayerMotionGet(omObjData *obj) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    return work->unkDA & 0x3FFF;
}

// Groups the current motion into a state bit.
s32 MgPlayerStateGet(omObjData *obj) {
    MinigameMotionWork *work = obj->data;
    s32 ret;
    u16 id;

    if (work->loopCount == 0xFFFF) {
        return 1;
    }
    id = MgPlayerMotionGet(obj);
    switch (id) {
        case 0:
        case 11:
        case 24:
            ret = 2;
            break;
        case 16:
            ret = 0x20000;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            ret = 4;
            break;
        case 25:
        case 27:
            ret = 8;
            break;
        case 26:
            ret = 0x10;
            break;
        case 6:
            ret = 0x20;
            break;
        case 20:
            ret = 0x80;
            break;
        case 5:
            ret = 0x40;
            break;
        case 7:
            ret = 0x100;
            break;
        case 8:
            ret = 0x200;
            break;
        case 21:
            ret = 0x10000;
            break;
        case 18:
        case 19:
        case 28:
        case 30:
        case 31:
        case 33:
        case 34:
            ret = 0x8000;
            break;
        case 9:
        case 12:
        case 29:
            ret = 0x400;
            break;
        case 10:
        case 23:
            ret = 0x800;
            break;
        case 13:
        case 14:
        case 15:
            ret = 0x1000;
            break;
        case 17:
            ret = 0x2000;
            break;
        case 32:
            ret = 0x4000;
            break;
        case 35:
            ret = 0x40000;
            break;
        case 36:
            ret = 0x80000;
            break;
        case 37:
            ret = 0x100000;
            break;
        default:
            ret = id >= 38 ? 0x200000 : 0;
            break;
    }
    work->stateBits = ret;
    return ret;
}

// Restarts a model's motion once it has finished.
void MgModelMotionRewind(u8 mdl) {
    f32 frame;

    if (mdl != 0) {
        frame = HmfModelData[mdl].motionTime;
        if (frame >= Hu3DMotionData[HmfModelData[mdl].motionNo].unk02) {
            Hu3DModelAttrChange(mdl, 4, 4);
        }
    }
}

// Does that for the effect models (slots 3 to 8).
void MgPlayerEffectRewind(omObjData *obj) {
    s32 i;

    for (i = 3; i < 9; i++) {
        if (i >= obj->mdlcnt) {
            break;
        }
        MgModelMotionRewind((u8)obj->model[i]);
    }
}

// Shows one effect model at a position.
void MgPlayerEffectPlay(omObjData *obj, u8 part, f32 x, f32 y, f32 z, f32 rx, f32 ry) {
    u8 mdl = obj->model[part];
    f32 frame;

    if (obj->mdlcnt <= part) {
        return;
    }
    if (mdl != 0) {
        frame = HmfModelData[mdl].motionTime;
        if (frame >= Hu3DMotionData[HmfModelData[mdl].motionNo].unk02) {
            if (HmfModelData[mdl].hmf->unk98 != NULL) {
                HmfModelData[mdl].hmf->unk98->unk08 = 0.0f;
            }
            Hu3DMotionTimeSet(mdl, 0.0f);
        }
        Hu3DModelAttrChange(mdl, 4, 0);
        Hu3DModelPosSet(mdl, x, y, z);
        Hu3DModelRotSet(mdl, rx, ry, 0.0f);
    }
}

// Sets the face animation for the current motion (best guess).
void MgPlayerMotionTexSet(omObjData *obj) {
    func_800E1BA8_minigame_ObjData *data = obj->data;
    u16 *motion = obj->motion;
    s16 flag = (data->unkD8 & 1) ? 2 : 0;
    s16 id;
    s16 model;

    if (data->unkE8[22].unk00 & 4) {
        id = motion[22] & 0x3FFF;
        model = obj->model[0];
        Hu3DMotionOverlaySet(model, id, flag);
    } else {
        id = HmfModelData[obj->motion[22] & 0x3FFF].motionNo;
        model = obj->model[0];
        Hu3DMotionOverlaySet(model, id, flag);
    }
}

// Starts a requested motion on the model, or else counts the finished loops of the current one.
void MgPlayerMotionUpdate(omObjData *obj) {
    u16 model = obj->model[0];
    MinigameMotionWork *work = obj->data;
    MinigameMotionChange *change;
    f32 frame;
    s16 motion;
    s32 attr;
    u16 blend;
    s16 chr;
    func_800E1BA8_minigame_UnkE8_ObjData *entry;

    if (work->changeF != 0) {
        chr = GwPlayer[work->player].chr;
        attr = 0;
        if (work->loopNum != 0) {
            change = &work->change;
            if (change->attr & 4) {
                motion = obj->motion[change->motionNo] & 0x3FFF;
                work->motionLength = Hu3DMotionMaxTimeGet(motion);
                blend = work->motionLength / 5.0f;
            } else {
                motion = HmfModelData[obj->motion[change->motionNo] & 0x3FFF].motionNo;
                work->motionLength = Hu3DMotionData[HmfModelData[obj->motion[change->motionNo] & 0x3FFF].motionNo].unk02;
                blend = work->motionLength / 5.0f;
            }
            if (change->attr & 1) {
                attr = 2;
            }
            if (change->voiceNo >= 0) {
                HuCharTexAnimStart(work->voiceModelNo, work->voiceMotionNo, chr, change->voiceNo);
            }
            Hu3DMotionShiftSet(model, motion, 0, blend, attr);
            HmfModelData[model].nextMotionLength = change->unk0C;
            if (work->flags & 0x100) {
                MgPlayerMotionTexSet(obj);
            }
        }
        work->changeF = 0;
    } else {
        entry = &work->unkE8[(u16)MgPlayerMotionGet(obj)];
        if (entry->unk00 & 1) {
            return;
        }
        frame = Hu3DMotionShiftTimeGet(model);
        if (frame == -1.0f) {
            frame = HmfModelData[model].motionTime;
        }
        if (frame >= work->motionLength) {
            work->loopCount++;
            if (work->loopNum <= work->loopCount) {
                work->loopNum = 0;
                work->loopCount = 0xFFFF;
            }
        }
    }
}

extern u16 mgBlinkHoldCnt;
void Hu3DMotionNext(HmfModel *, u16);
void MgPlayerSquashStart(omObjData *, u8);

// Squash and stretch after being flattened, squeezing under something overhead, and the blinking
// after a hit.
void MgPlayerSquashUpdate(omObjData *obj) {
    MinigameMotionWork *work = obj->data;
    u16 start;
    u16 end;
    u16 time;
    f32 width;
    f32 height;
    f32 t;
    s16 attr;

    if (work->flags & 7) {
        work->squashTime += 2;
        if (work->flags & 2) {
            start = 60;
            end = 106;
            height = 0.6f;
            width = work->squashScale * 1.4f;
        } else {
            start = 120;
            end = 166;
            height = 0.1f;
            width = work->squashScale * 1.6f;
            if (work->squashTime >= 120 && (work->flags & 1)) {
                work->flags = (work->flags & ~1) | 4;
            }
        }
        if (work->squashTime < end) {
            if (work->squashTime <= start) {
                obj->scale.x = obj->scale.z = width;
                obj->scale.y = height;
            } else if (work->squashTime <= start + 10) {
                t = work->squashTime - start;
                obj->scale.y = t * 0.05f + 0.2;
                obj->scale.z = obj->scale.x = 1.8 - t * 0.08f;
            } else if (work->squashTime <= start + 20) {
                t = work->squashTime - (start + 10);
                obj->scale.y = 0.9 - t * 0.05f;
                obj->scale.z = obj->scale.x = t * 0.05f + 1.0;
            } else if (work->squashTime <= start + 30) {
                t = work->squashTime - (start + 20);
                obj->scale.y = t * 0.05f + 0.7;
                obj->scale.z = obj->scale.x = 1.4 - t * 0.04f;
            } else if (work->squashTime <= start + 38) {
                t = work->squashTime - (start + 30);
                obj->scale.y = 1.3 - t * 0.1f;
                obj->scale.z = obj->scale.x = t * 0.02f + 1.0;
            } else {
                t = work->squashTime - (start + 38);
                obj->scale.y = t * 0.1f + 0.3;
                obj->scale.z = obj->scale.x = 1.1 - t * 0.01f;
            }
        } else {
            obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
            work->flags &= ~7;
            work->squashTime = 0;
        }
    } else if (work->ceilingY != 65536.0f) {
        if (work->velY == 1000.0f) {
            if (obj->scale.y <= 0.5f) {
                MgPlayerSquashStart(obj, 1);
            } else {
                obj->scale.y = work->squeezeScale;
                obj->scale.x = obj->scale.z = (1.0f - work->squeezeScale) * 2.0f + 1.0f;
            }
        }
    } else {
        work->squeezeScale = obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    }
    if (work->blinkTime != 0) {
        time = work->blinkTime;
        work->blinkTime--;
        if (work->blinkTime == 0) {
            if (mgBlinkHoldCnt != 0) {
                work->blinkTime = time;
            } else {
                work->blinkFrame = 1;
            }
        }
        attr = (work->blinkFrame & 1) ? 0 : 4;
        Hu3DModelAttrChange(obj->model[0], 4, attr);
        if (attr != 0) {
            Hu3DMotionNext(&HmfModelData[obj->model[0]], 2);
        }
        work->blinkFrame = (work->blinkFrame + 1) & 3;
    }
    MgPlayerEffectRewind(obj);
}

// Starts a squash effect.
void MgPlayerSquashStart(omObjData *obj, u8 bits) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk50 |= bits;
    work->unkA8 = 0;
}

// Fills in the request for the next motion.
void MgMotionTimerSet(MinigameMotionChange *change, u16 attr, u16 motionNo, u16 param, s16 voiceNo) {
    change->attr = attr;
    change->motionNo = motionNo;
    change->unk08 = 0;
    change->unk0C = param;
    change->voiceNo = voiceNo;
}

// True if the player is in this motion.
s32 MgPlayerMotionCheck(omObjData *obj, u16 motion) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    return work->unkDA == motion;
}

// Same, taking the work.
s32 MgWorkMotionCheck(func_800E1BA8_minigame_ObjData *work, u16 motion) {
    return work->unkDA == motion;
}

// Changes motion if the current one can be interrupted.
s32 MgPlayerMotionSet(omObjData *obj, u16 motion) {
    MinigameMotionWork *work = obj->data;
    func_800E1BA8_minigame_UnkE8_ObjData *entry;
    u16 unk00;
    u16 unk02;
    s16 unk04;

    if (work->motionLockF != 0) {
        return 0;
    }
    entry = &work->unkE8[(u16)MgPlayerMotionGet(obj)];
    if (work->loopCount != 0xFFFF) {
        if (entry->unk00 & 2) {
            return 0;
        }
        if (MgWorkMotionCheck((func_800E1BA8_minigame_ObjData *)work, motion) != 0) {
            return 0;
        }
    }
    entry = &work->unkE8[motion];
    if ((u16)obj->motion[motion] == 0xFFFF) {
        return 0;
    }
    unk00 = entry->unk00;
    unk02 = entry->unk02;
    unk04 = entry->unk04;
    work->loopCount = 0;
    work->loopNum = 1;
    MgMotionTimerSet(&work->change, unk00, motion, unk02, unk04);
    work->changeF = 1;
    return 1;
}

// Changes motion without that check.
s32 MgPlayerMotionForce(omObjData *obj, u16 motion) {
    MinigameMotionWork *work = obj->data;
    func_800E1BA8_minigame_UnkE8_ObjData *entry;
    u16 unk00;
    u16 unk02;
    s16 unk04;

    if (work->motionLockF != 0 || (entry = &work->unkE8[motion], (u16)obj->motion[motion] == 0xFFFF)) {
        return 0;
    }
    unk00 = entry->unk00;
    unk02 = entry->unk02;
    unk04 = entry->unk04;
    work->loopCount = 0;
    work->loopNum = 1;
    MgMotionTimerSet(&work->change, unk00, motion, unk02, unk04);
    work->changeF = 1;
    return 1;
}

// Plays a motion after swapping in another one (best guess).
s32 MgPlayerMotionSwapPlay(omObjData *obj, u16 motion, u16 attr) {
    MinigameMotionWork *work = obj->data;

    if (MgPlayerMotionForce(obj, motion) == 1) {
        MgPlayerMotionSwap(obj, 0x16, attr);
        work->flags |= 0x100;
        return 1;
    }
    return 0;
}

// Copies one motion slot to another.
void MgPlayerMotionCopy(omObjData *obj, s32 src, s32 dst) {
    obj->motion[dst] = obj->motion[src];
}

// Sets a motion slot's flags and second value (its use is unknown).
void MgPlayerMotionAttrSet(omObjData *obj, s32 slot, s16 attr, s16 param) {
    func_800E1BA8_minigame_ObjData *work = obj->data;
    func_800E1BA8_minigame_UnkE8_ObjData *entry = &work->unkE8[slot];

    entry->unk00 = attr;
    entry->unk02 = param;
}

// Swaps two motion slots.
void MgPlayerMotionSwap(omObjData *obj, s32 a, s32 b) {
    func_800E1BA8_minigame_ObjData *data = obj->data;
    func_800E1BA8_minigame_UnkE8_ObjData *entryA;
    func_800E1BA8_minigame_UnkE8_ObjData *entryB;
    s32 motion;
    s16 unk00;
    s16 unk02;
    s16 unk04;

    motion = obj->motion[a];
    obj->motion[a] = obj->motion[b];
    obj->motion[b] = motion;
    entryA = &data->unkE8[a];
    entryB = &data->unkE8[b];
    unk02 = entryA->unk02;
    unk00 = entryA->unk00;
    unk04 = entryA->unk04;
    entryA->unk02 = entryB->unk02;
    entryA->unk00 = entryB->unk00;
    entryA->unk04 = entryB->unk04;
    entryB->unk02 = unk02;
    entryB->unk00 = unk00;
    entryB->unk04 = unk04;
}

// Puts a motion file in a slot.
void MgPlayerMotionRegister(omObjData *obj, u16 index, s32 dataNum, s16 attr, u16 param) {
    s16 motion = MotionModelRead(dataNum);
    func_800E1BA8_minigame_ObjData *data;
    func_800E1BA8_minigame_UnkE8_ObjData *entry;

    if (motion >= 0) {
        data = obj->data;
        obj->motion[index] = motion;
        entry = &data->unkE8[index];
        entry->unk00 = attr;
        entry->unk02 = param;
    }
}

// Same, reading the motion from a data file.
void MgPlayerMotionRegisterData(omObjData *obj, u16 index, s32 dataNum, s32 attr, u16 param) {
    func_800E1BA8_minigame_ObjData *data;
    func_800E1BA8_minigame_UnkE8_ObjData *entry;
    s16 motion;

    motion = Hu3DMotionCreate(DataRead(dataNum), 0x18);
    if (motion < 0) {
        return;
    }
    data = (func_800E1BA8_minigame_ObjData *)obj->data;
    obj->motion[index] = motion;
    entry = &data->unkE8[index];
    entry->unk00 = attr | 4;
    entry->unk02 = param;
}

// Finds the resource already loaded for a data number (best guess).
s16 MgPlayerMotionSeFind(omObjData *obj, s32 dataNum) {
    func_800E1BA8_minigame_ObjData *data = obj->data;
    s32 i;

    for (i = 0; i < obj->mtncnt; i++) {
        if (data->unkE8[i].unk08 == dataNum) {
            return data->unkE8[i].unk04;
        }
    }
    return HuSprAnimDataLoad(dataNum);
}

extern s32 mgCharMotFileTbl[][7];
extern s32 CharModelFileTbl[][6];

// Registers a motion with a per-character resource (best guess).
void MgPlayerMotionRegisterChr(omObjData *obj, u16 index, s32 dataNum, s16 attr, u16 param, s32 resNo) {
    s16 motion = MotionModelRead(dataNum);
    func_800E1BA8_minigame_ObjData *data;
    func_800E1BA8_minigame_UnkE8_ObjData *entry;
    s32 chr;
    s32 file;

    if (motion >= 0) {
        data = obj->data;
        obj->motion[index] = motion;
        entry = &data->unkE8[index];
        entry->unk00 = attr;
        entry->unk02 = param;
        chr = GwPlayer[data->playerNo].chr;
        file = mgCharMotFileTbl[chr][(s16)resNo] | CharModelFileTbl[chr][0];
        entry->unk04 = MgPlayerMotionSeFind(obj, file);
        entry->unk08 = file;
    }
}

// Same, reading the motion from a data file (best guess).
void MgPlayerMotionRegisterChrData(omObjData *obj, u16 index, s32 dataNum, s32 attr, u16 param, s32 resNo) {
    s16 motion = Hu3DMotionCreate(DataRead(dataNum), 0x18);
    func_800E1BA8_minigame_ObjData *data;
    func_800E1BA8_minigame_UnkE8_ObjData *entry;
    s32 chr;
    s32 file;

    if (motion >= 0) {
        data = obj->data;
        obj->motion[index] = motion;
        entry = &data->unkE8[index];
        entry->unk00 = attr | 4;
        entry->unk02 = param;
        chr = GwPlayer[data->playerNo].chr;
        file = mgCharMotFileTbl[chr][(s16)resNo] | CharModelFileTbl[chr][0];
        entry->unk04 = MgPlayerMotionSeFind(obj, file);
        entry->unk08 = file;
    }
}
