#include "common.h"
#include "../ovl_81_name/ovl_81.h"
#include "staff.h"
void HuParticleSetup(s16, s32, s32, void (*)(s16));
void HuParticleFlagSet(s16, s32, s32);
s32 HuParticleFlagGet(s16);
void HuParticleCountSet(s16, s32);
void staff_SetBurstPicture(s16, u32);
typedef struct Particle30 {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ char unk03[5];
    /* 0x08 */ f32 life;
    /* 0x0C */ Vec pos;
    /* 0x18 */ char unk18[0xC];
    /* 0x24 */ Vec vel;
} Particle30; // sizeof 0x30
Particle30 *staff_EmitSpark(s16 model, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz, u8 r, u8 g, u8 b);
typedef struct StaffBurstParticle {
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
    /* 0x24 */ f32 targetX;
    /* 0x28 */ f32 targetY;
    /* 0x2C */ f32 used;
} StaffBurstParticle; // sizeof 0x30
void staff_UpdateBurst(s16 model);
void staff_UpdateTrail(s16 modelId);
typedef struct StaffCast {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    s16 model;
    s16 motionModel;
    s16 faceAnim;
    s16 shadow;
} StaffCast;
typedef struct StaffFlyer {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ Vec circle; // x angle, y radius, z angle of the hop
    /* 0x24 */ f32 hopHeight;
    /* 0x28 */ s16 model;
    /* 0x2A */ s16 step;
} StaffFlyer; // sizeof 0x2C
typedef struct StaffFirework {
    /* 0x00 */ s32 picture;
    /* 0x04 */ s16 flags;
    /* 0x06 */ s16 burstTime;
    /* 0x08 */ s16 flightTime;
    /* 0x0A */ s16 nextFlightTime;
    /* 0x0C */ Vec target;
    /* 0x18 */ Vec start;
} StaffFirework;
typedef struct StaffModelDef {
    /* 0x00 */ s32 dataNum;
    /* 0x04 */ s32 attr;
    /* 0x08 */ char unk08[2];
    /* 0x0A */ s16 motion;
    /* 0x0C */ char unk0C[0x1C];
} StaffModelDef; // sizeof 0x28
void staff_ModelListCreate(StaffModelDef *, s16 *, s32);
void staff_YoshiMove(s16 *state, f32 *angle, f32 *rotY, StaffCast *statue);
void staff_FlyerMove(StaffFlyer *flyer);
void staff_FlyerCreate(StaffFlyer *actors);
void staff_CastCreate(StaffCast *cast);
extern f32 staff_CameraFov;
extern s8 staff_CameraFixedF;
extern StaffModelDef staff_CastSceneModelList[];
extern Vec staff_CameraFixedTarget;
extern Vec staff_CameraFixedEye;
extern f32 staff_CameraFar;
extern f32 staff_CameraNear;
typedef struct StaffSpiralWork {
    char unk_00[0x18];
    s32 startX;
    f32 startY;
    s32 startZ;
    char unk_24[0x28];
} StaffSpiralWork;
void staff_SpiralSparksProcess(void);
typedef struct StaffFireworkWork {
    /* 0x00 */ u32 picture;
    /* 0x04 */ s16 flags;
    /* 0x06 */ s16 burstTime;
    /* 0x08 */ s16 flightTime;
    /* 0x0A */ s16 nextFlightTime;
    /* 0x0C */ Vec target;
    /* 0x18 */ Vec start;
    /* 0x24 */ Vec flyTarget;
    /* 0x30 */ Vec flyStart;
    /* 0x3C */ f32 swayX;
    /* 0x40 */ f32 swayY;
    /* 0x44 */ f32 swayZ;
    /* 0x48 */ f32 swayPhase;
} StaffFireworkWork; // sizeof 0x4C
void staff_FireworkProcess(void);
extern Vec staff_FlyerPosList[];
s32 staff_RandUpdate(void);
void *HuMemAllocTag(s32, s16);
u16 MotionModelRead(s32 file);
void HuWinMesTPLvlSet(s16, s32);
void staff_ActorRetire(void *proc, s16 model);
s16 staff_ActorAttach(Process *proc, s16 *model, s16 *mot, Vec *pos);
void staff_ActorFollow(void *proc, s16 model, Vec *pos);
void staff_ActorProc(void);
void staff_PageSprShow(s16 type, s16 index, s16 show);
void staff_PageSprPosSet(s16 type, s16 index, s16 x, s16 y);
void staff_PageSprSet(s16 type, s16 index, s32 id, s16 x, s16 y);

// Create the text window.
void staff_TextWinCreate(s16 *windows, s16 count) {
    s16 *win = windows;
    s32 i;
    s16 id;
    s16 n;

    n = count;
    for (i = 0; i < n; i++) {
        id = HuWinCreate(-120, -50, 240, 20, 0, 12);
        *win = id;
        HuWinCenterPointSet(id, 120, 10);
        HuWinMesSpeedSet(id, 0);
        HuWinBGTPLvlSet(id, 0);
        HuWinMesPalSet(id, 2, 0xFF, 0, 0);
        HuWinMesPalSet(id, 4, 0, 0x90, 0);
        HuWinMesPalSet(id, 5, 0, 0xB0, 0xC0);
        HuWinMesPalSet(id, 6, 0xFF, 0xAD, 0);
        HuWinMesPalFirstSet(id, 0x40, 0x40, 0x40);
        HuWinBGColSet(id, 0, 0, 0);
        HuWinMesColSet(id, 7);
        HuWinMesTPLvlSet(id, 0x100);
        HuWinDispOff(id);
        win++;
    }
}

// type: 1 a title line, 2 a picture, 3 a name, 4 a name with an actor on a plate, -1 end of page.
typedef struct StaffCredit {
    /* 0x00 */ s8 type;
    /* 0x01 */ s8 delay;
    /* 0x02 */ u16 id;
} StaffCredit;

typedef struct StaffScroll {
    /* 0x00 */ Vec pos;
    /* 0x0C */ s16 x;
    /* 0x0E */ s16 y;
    /* 0x10 */ s16 name;
    /* 0x12 */ s16 title;
    /* 0x14 */ s16 espr;
    /* 0x16 */ s16 model;
    /* 0x18 */ s16 mot;
    /* 0x1A */ s16 plate;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 type;
} StaffScroll; // sizeof 0x20

extern StaffCredit *staff_PageDefList[];
extern s32 staff_PageFrameSprList[];
void staff_PageSprSet(s16 type, s16 index, s32 id, s16 x, s16 y);
void staff_ActorRetire(void *proc, s16 model);
void staff_ActorFollow(void *proc, s16 model, Vec *pos);

// Process: scroll the pages of names up the screen, with name plates, actors and pictures.
void staff_CreditsPageProc(void) {
    StaffScroll work[12];
    s16 plates[16];
    s16 sprs[1];
    s16 esprs[1];
    StaffScroll *w;
    StaffCredit *entry;
    Process *proc;
    s16 *procData;
    s16 *state;
    s16 cur;
    s16 wait;
    s16 group;
    s16 count;
    s16 plateIdx;
    s16 nameIdx;
    s16 titleIdx;
    s16 m;
    s16 mdl;
    s16 done;
    s32 i;

    state = HuPrcCurrentGet()->user_data;
    proc = omAddPrcObj(staff_ActorProc, 0x4000, 0x1000, 0);
    HuPrcVSleep();
    procData = proc->user_data;
    for (w = work, i = 0; i < 12; i++, w++) {
        w->type = 0;
        w->model = -1;
        w->mot = -1;
        w->name = -1;
        w->title = -1;
        w->espr = -1;
        w->plate = -1;
        w->unk1C = -1;
    }
    m = -1;
    for (i = 0; i < 3; i++) {
        if (m < 0) {
            mdl = ModelRead3(0x160025, 0x2B9);
            m = mdl;
        } else {
            mdl = Hu3DModelLink(m);
        }
        plates[i] = mdl;
        Hu3DModelAttrChange(mdl, 4, 4);
    }
    for (i = 0; i < 1; i++) {
        sprs[i] = espFileLoad(staff_PageFrameSprList[i]);
        esprs[i] = InitEspriteSlot(sprs[i], 0, 0);
        espDispOff(esprs[i]);
    }
    plateIdx = 0;
    nameIdx = 0;
    titleIdx = 0;
    cur = 0;
    do {
        if (cur != *state) {
            switch (*state) {
                case 0:
                    break;
                case 1:
                    wait = 1;
                    entry = staff_PageDefList[0];
                    group = 1;
                    break;
            }
            cur = *state;
        }
        if (cur == 1) {
            if (group >= 0) {
                if (--wait == 0) {
                    if (entry->type == -1) {
                        entry = staff_PageDefList[group];
                        group++;
                        if (entry == NULL) {
                            group = -1;
                        }
                        wait += 127;
                    } else {
                        for (i = 0, w = work; i < 12; i++, w++) {
                            if (w->type == 0) {
                                break;
                            }
                        }
                        if (i < 12) {
                            w->x = 160;
                            w->y = 320;
                            w->pos.x = 0.0f;
                            w->pos.y = -480.0f;
                            w->pos.z = 380.0f;
                            w->type = entry->type;
                            switch (w->type) {
                                case 1:
                                    staff_PageSprSet(1, titleIdx, entry->id, w->x, w->y);
                                    w->title = titleIdx;
                                    titleIdx++;
                                    if (titleIdx >= 12) {
                                        titleIdx = 0;
                                    }
                                    break;
                                case 4:
                                    w->plate = plates[plateIdx];
                                    Hu3DModelAttrChange(w->plate, 4, 0);
                                    Hu3DModelPosSet(w->plate, w->pos.x, w->pos.y, w->pos.z);
                                    staff_ActorAttach(proc, &w->model, &w->mot, &w->pos);
                                    plateIdx++;
                                    if (plateIdx >= 3) {
                                        plateIdx = 0;
                                    }
                                case 3:
                                    staff_PageSprSet(0, nameIdx, entry->id, w->x, w->y);
                                    w->name = nameIdx;
                                    nameIdx++;
                                    if (nameIdx >= 6) {
                                        nameIdx = 0;
                                    }
                                    wait += 22;
                                    break;
                                case 2:
                                    w->espr = esprs[entry->id];
                                    espDispOn(w->espr);
                                    break;
                            }
                            wait += entry->delay;
                            entry++;
                            if (w->type == 1 && entry->type >= 3) {
                                wait += 22;
                            }
                            wait += 30;
                        } else {
                            wait = 1;
                        }
                    }
                }
            }
            for (w = work, i = 0, count = 0; i < 12; i++, w++) {
                if (w->type == 0) {
                    continue;
                }
                count++;
                done = 0;
                w->y--;
                if (w->type == 4) {
                    done = w->y < -63;
                } else if (w->y < -15) {
                    done++;
                }
                if (done) {
                    w->type = 0;
                    if (w->model >= 0) {
                        Hu3DModelAttrChange(w->model, 4, 4);
                        staff_ActorRetire(proc, w->model);
                    }
                    w->model = -1;
                    w->mot = -1;
                    if (w->title >= 0) {
                        staff_PageSprShow(1, w->title, 0);
                        w->title = -1;
                    }
                    if (w->espr >= 0) {
                        espDispOff(w->espr);
                        w->espr = -1;
                    }
                    if (w->name >= 0) {
                        staff_PageSprShow(0, w->name, 0);
                        w->name = -1;
                    }
                    if (w->plate >= 0) {
                        Hu3DModelAttrChange(w->plate, 4, 4);
                        w->plate = -1;
                    }
                } else {
                    switch (w->type) {
                        case 1:
                            if (w->title >= 0) {
                                staff_PageSprPosSet(1, w->title, w->x, w->y);
                            }
                            break;
                        case 4:
                            w->pos.y = 288.0 - w->y * 2.4;
                            Hu3DModelPosSet(w->plate, w->pos.x, w->pos.y, w->pos.z);
                            if (w->model >= 0) {
                                staff_ActorFollow(proc, w->model, &w->pos);
                            }
                        case 3:
                            staff_PageSprPosSet(0, w->name, w->x, w->y);
                            break;
                        case 2:
                            espPosSet(w->espr, w->x, w->y);
                            break;
                    }
                }
            }
            if (count == 0 && group < 0) {
                *state = -1;
            }
        }
        HuPrcVSleep();
    } while (cur >= 0);
    procData[2] = 1;
    for (i = 0; i < 3; i++) {
        Hu3DModelKill(plates[i]);
    }
    for (i = 0; i < 1; i++) {
        espKill(esprs[i]);
        HuSprKill(sprs[i]);
    }
    HuPrcVSleep();
    *state = 0;
    omDelPrcObj(NULL);
    while (1) {
        HuPrcVSleep();
    }
}

// Run Yoshi back and forth past the others, turning around at each end.
void staff_YoshiMove(s16 *state, f32 *angle, f32 *rotY, StaffCast *yoshi) {
    Vec buf;
    Vec *pos = &buf;
    f32 c;
    f32 rot;

    *pos = yoshi->pos;

    switch (*state) {
        case 0:
            pos->x += 6.2666669f;
            if (pos->x >= 260.0f) {
                (*state)++;
                *angle = 0.0f;
            }
            break;
        case 1:
            *angle += 12.0f;
            if (*angle >= 180.0f) {
                *angle = 180.0f;
                (*state)++;
            }
            c = cosdf(*angle) * 6.2666669f;
            pos->x += c;
            rot = 90.0f - *angle;
            *rotY = rot;
            break;
        case 2:
            pos->x -= 6.2666669f;
            if (pos->x <= -680.0f) {
                (*state)++;
                *angle = 0.0f;
            }
            break;
        case 3:
            *angle += 12.0f;
            if (*angle >= 180.0f) {
                *angle = 180.0f;
                *state = 0;
            }
            c = cosdf(*angle) * -6.2666669f;
            pos->x += c;
            rot = *angle + -90.0f;
            *rotY = rot;
            break;
    }
    yoshi->pos.x = pos->x;
    Hu3DModelPosSet(yoshi->model, pos->x, pos->y, pos->z);
    Hu3DModelPosSet(yoshi->shadow, pos->x, 0.0f, pos->z);
    Hu3DModelRotSet(yoshi->model, yoshi->rot.x, *rotY - 8.0f, yoshi->rot.z);
}

// Move the three winged models: the first keeps pace with Yoshi, the other two circle, and all bob up and down.
void staff_FlyerMove(StaffFlyer *flyer) {
    Vec pos[3];
    StaffFlyer *p;
    Vec *v;
    s32 i;
    f32 ang;
    f32 rot;
    f32 s;
    f32 c;

    for (p = flyer, v = pos, i = 0; i < 3; i++, p++, v++) {
        *v = p->pos;
        p->circle.z += 25.714285f;
        if (p->circle.z >= 180.0f) {
            p->circle.z -= 180.0f;
            ang = (staff_RandUpdate() & 0x1FU) - 15.0f;
            ang += 20.0f;
            p->hopHeight = ang;
        }
        ang = sindf(p->circle.z) * p->hopHeight;
        v->y = ang + v->y;
    }
    p = flyer;
    v = pos;
    switch (p->step) {
        case 0:
            v->x += 6.2666669f;
            if (v->x >= 260.0f) {
                p->step++;
                p->circle.x = 0.0f;
            }
            break;
        case 1:
            p->circle.x += 12.0f;
            if (p->circle.x >= 180.0f) {
                p->circle.x = 180.0f;
                p->step++;
            }
            s = cosdf(p->circle.x) * 6.2666669f;
            v->x = s + v->x;
            rot = p->circle.x + -90.0f;
            p->rot.y = rot;
            break;
        case 2:
            v->x -= 6.2666669f;
            if (v->x <= -680.0f) {
                p->step++;
                p->circle.x = 0.0f;
            }
            break;
        case 3:
            p->circle.x += 12.0f;
            if (p->circle.x >= 180.0f) {
                p->circle.x = 180.0f;
                p->step = 0;
            }
            s = cosdf(p->circle.x) * -6.2666669f;
            v->x = s + v->x;
            rot = 90.0f - p->circle.x;
            p->rot.y = rot;
            break;
    }
    p->pos.x = v->x;
    for (p = flyer + 1, v = &pos[1], i = 1; i < 3; i++, p++, v++) {
        ang = p->circle.x;
        switch (i) {
            case 1:
                ang += 6.0f;
                rot = -90.0f;
                break;
            case 2:
                ang -= 5.0f;
                rot = 90.0f;
                break;
        }
        if (ang < 0.0f) {
            ang += 360.0f;
        } else if (ang >= 360.0f) {
            ang -= 360.0f;
        }
        p->circle.x = ang;
        s = sindf(ang) * p->circle.y;
        c = cosdf(ang) * p->circle.y;
        v->x = s + v->x;
        v->z = c + v->z;
        rot += ang;
        if (rot < 0.0f) {
            rot += 360.0f;
        } else if (rot >= 360.0f) {
            rot -= 360.0f;
        }
        p->rot.y = rot;
    }
    for (p = flyer, v = pos, i = 0; i < 3; i++, p++, v++) {
        Hu3DModelPosSet(p->model, v->x, v->y, v->z);
        Hu3DModelRotSet(p->model, p->rot.x, p->rot.y, p->rot.z);
    }
}

// Create the three winged models.
void staff_FlyerCreate(StaffFlyer *actors) {
    s16 base = -1;
    StaffFlyer *actor;
    s32 i;
    s16 model;

    for (actor = actors, i = 0; i < 3; i++, actor++) {
        if (base < 0) {
            model = Hu3DModelCreate(DataReadTemp(0xA015E), 0x2B9);
            base = model;
        } else {
            model = Hu3DModelLink(base);
        }
        actor->model = model;
        Hu3DMotionAttrChange(model, -1, 2);
        actor->pos = staff_FlyerPosList[i];
        Hu3DModelPosSet(model, actor->pos.x, actor->pos.y, actor->pos.z);
        actor->rot.x = actor->rot.y = actor->rot.z = 0.0f;
        actor->hopHeight = 30.0f;
        switch (i) {
            case 0:
                Hu3DModelScaleSet(model, 0.8f, 0.8f, 0.8f);
                actor->rot.y = -90.0f;
                Hu3DModelRotSet(model, 0.0f, -90.0f, 0.0f);
                actor->circle.z = 0.0f;
                actor->circle.x = 0.0f;
                actor->circle.y = 0.0f;
                break;
            case 1:
                Hu3DModelScaleSet(model, 0.4f, 0.4f, 0.4f);
                actor->circle.z = 60.0f;
                actor->circle.x = 0.0f;
                actor->circle.y = 50.0f;
                break;
            case 2:
                Hu3DModelScaleSet(model, 0.4f, 0.4f, 0.4f);
                actor->circle.z = 120.0f;
                actor->circle.x = 180.0f;
                actor->circle.y = 80.0f;
                break;
        }
        actor->step = 0;
    }
}

typedef struct StaffCastDef {
    /* 0x00 */ s32 file;
    /* 0x04 */ s32 motFile;
    /* 0x08 */ s32 animFile;
    /* 0x0C */ char *animName;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec rot;
} StaffCastDef;
extern StaffCastDef staff_CastDefList[];

// Create the eight playable characters, each with a motion, a face animation and a shadow.
void staff_CastCreate(StaffCast *cast) {
    StaffCastDef *def = staff_CastDefList;
    StaffCast *work = cast;
    void *data;
    s16 shadow = -1;
    s16 model;
    s16 shadowModel;
    s32 i;

    for (i = 0; i < 8; i++, work++, def++) {
        work->model = model = Hu3DModelCreate(DataReadTemp(def->file), 0x2A9);
        data = DataReadTemp(def->animFile);
        work->faceAnim = HmfAnimCreate(HmfModelData[model].hmf, data, 0, def->animName);
        HuMemMemoryFreePerm(data);
        Hu3DModelRemakeStatic(model);
        Hu3DModelDynamicFree(model);
        work->motionModel = Hu3DModelCreate(DataReadTemp(def->motFile), 0x1D);
        Hu3DMotionCopy(model, work->motionModel);
        Hu3DMotionAttrChange(model, -1, 2);
        Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
        work->pos = def->pos;
        Hu3DModelPosSet(model, work->pos.x, work->pos.y, work->pos.z);
        work->rot = def->rot;
        Hu3DModelRotSet(model, def->rot.x, def->rot.y, def->rot.z);
        work->shadow = -1;
        if (i != 0) {
            if (shadow < 0) {
                shadow = Hu3DModelCreate(DataReadTemp(9), 0x299);
                shadowModel = shadow;
            } else {
                shadowModel = Hu3DModelLink(shadow);
            }
            work->shadow = shadowModel;
            Hu3DModelPosSet(shadowModel, work->pos.x, 0.0f, work->pos.z);
            Hu3DModelScaleSet(shadowModel, 1.2f, 1.2f, 1.2f);
        }
    }
}

// Process: the scene with the eight characters and the winged models.
void staff_CastSceneProc(void) {
    s16 models[3][2];
    StaffCast cast[8];
    StaffFlyer flyers[3];
    s16 yoshiStep;
    f32 yoshiAngle;
    f32 yoshiRotY;
    s16 unused;
    s16 *state;
    s16 cur;
    s32 i;
    StaffFlyer *flyer;
    StaffCast *member;
    s16 *sceneModel;

    state = HuPrcCurrentGet()->user_data;
    HmfLightDirSet(1, 0.0f, 0.0f, 100.0f);
    MBDBackArchiveInit(hvq_data_ROM_START);
    MBDBackLoad(0x20);
    MBDCameraRangeSet(1000.0f, 10000.0f);
    MBDBackScaleProcKill();
    staff_CameraFixedF = 1;
    staff_CameraFixedEye.x = 350.0f;
    staff_CameraFixedEye.y = 190.0f;
    staff_CameraFixedEye.z = 3770.0f;
    staff_CameraFixedTarget.x = -1000.0f;
    staff_CameraFixedTarget.y = 130.0f;
    staff_CameraFixedTarget.z = 450.0f;
    staff_CameraFov = 40.0f;
    Hu3DCamSetPerspective(0, 40.0f, staff_CameraNear, staff_CameraFar);
    staff_ModelListCreate(staff_CastSceneModelList, &models[0][0], 3);
    staff_CastCreate(cast);
    staff_FlyerCreate(flyers);
    *state = 0;
    yoshiStep = 0;
    yoshiRotY = 90.0f;
    yoshiAngle = 0.0f;
    for (cur = 0; cur >= 0;) {
        if (cur != *state) {
            if (*state == -1) {
                cur = -1;
            } else {
                cur = *state;
                staff_FlyerMove(flyers);
                staff_YoshiMove(&yoshiStep, &yoshiAngle, &yoshiRotY, &cast[3]);
                HuPrcVSleep();
            }
        } else {
            staff_FlyerMove(flyers);
            staff_YoshiMove(&yoshiStep, &yoshiAngle, &yoshiRotY, &cast[3]);
            HuPrcVSleep();
        }
    }

    for (sceneModel = models[0], i = 0; i < 3; i++, sceneModel += 2) {
        Hu3DModelKill(*sceneModel);
    }
    for (member = cast, i = 0; i < 8; i++, member++) {
        Hu3DModelKill(member->model);
        Hu3DModelKill(member->motionModel);
        HmfAnimKill(member->faceAnim);
        if (member->shadow >= 0) {
            Hu3DModelKill(member->shadow);
        }
    }

    for (flyer = flyers, i = 0; i < 3; i++, flyer++) {
        Hu3DModelKill(flyer->model);
    }

    MBDBackKill();
    MBDBackClose();
    *state = 0;
    while (1) {
        HuPrcVSleep();
    }
}

// Put a shadow under a falling model.
void staff_ShadowPlace(s16 model, Vec *pos) {
    f32 y = pos->y;
    f32 scale;
    f32 dx;
    f32 dz;

    scale = 400.0f - y;
    if (scale < 0.0f) {
        scale = 0.0f;
    }
    scale *= 0.0015f;
    Hu3DModelScaleSet(model, scale, scale, scale);
    dx = y * 0.20000000298023224;
    dz = y * 0.3464000051617622;
    dx += pos->x;
    dz += pos->z;
    Hu3DModelPosSet(model, dx, 0.0f, dz);
    if (y >= 80.0f) {
        Hu3DModelAttrChange(model, 4, 4);
    } else {
        Hu3DModelAttrChange(model, 4, 0);
    }
}

extern s16 staff_PadNo;

// Drop Tumble: it rolls as it falls and bounces twice, rumbling the controller, then settles on a
// face with a small wobble.
void staff_TumbleDrop(s16 model, s16 shadow, Vec *posIn) {
    Vec pos;
    f32 rx;
    f32 ry;
    f32 *rp;
    f32 rz;
    f32 angle;
    f32 vel;
    f32 rem;
    s32 r;
    s32 i;

    rz = 0.0f;
    ry = 0.0f;
    rx = 0.0f;
    r = staff_RandUpdate();
    i = r & 0xF;
    if (i >= 10) {
        rz = -90.0f;
        rp = &ry;
    } else {
        rp = &rx;
    }
    r >>= 4;
    i = (r & 3) * 90;
    angle = i;
    vel = 0.0f;
    i = 0;
    pos = *posIn;
    do {
        angle -= 10.0f;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        vel += 2.0f;
        pos.y -= vel;
        if (pos.y <= 0.0f) {
            pos.y = 0.0f;
            vel *= -0.5;
            RepeatVibrator(staff_PadNo, 5, 0, 5);
            i++;
        }
        pos.z -= 8.0f;
        Hu3DModelPosSet(model, pos.x, pos.y + 22.0f, pos.z);
        *rp = angle;
        Hu3DModelRotSet(model, rx, ry, rz);
        staff_ShadowPlace(shadow, &pos);
        HuPrcVSleep();
    } while (i < 2);
    i = angle;
    rem = i % 90;
    if (rem >= 10.0f) {
        r = i = (s32)rem / 10;
        vel = pos.y / r;
        for (; r != 0; r--) {
            angle -= 10.0f;
            pos.y -= vel;
            pos.z -= 8.0f;
            Hu3DModelPosSet(model, pos.x, pos.y + 22.0f, pos.z);
            *rp = angle;
            Hu3DModelRotSet(model, rx, ry, rz);
            staff_ShadowPlace(shadow, &pos);
            HuPrcVSleep();
        }
    }
    pos.y = 0.0f;
    Hu3DModelPosSet(model, pos.x, 22.0f, pos.z);
    *rp -= 8.0f;
    Hu3DModelRotSet(model, rx, ry, rz);
    HuPrcVSleep();
    *rp += 12.0f;
    Hu3DModelRotSet(model, rx, ry, rz);
    HuPrcVSleep();
    *rp -= 4.0f;
    Hu3DModelRotSet(model, rx, ry, rz);
    HuPrcVSleep();
}

void espAttrSet(u16, s32);
void staff_ShadowPlace(s16 model, Vec *pos);
void staff_TumbleDrop(s16 model, s16 shadow, Vec *posIn);
extern Vec staff_TumbleStartPos;
extern s32 staff_EndSprList[3];

// Process: the closing screen, a picture of the Mario Party box on a table. At state 1 Tumble
// drops onto it and END fades in.
void staff_EndingSceneProc(void) {
    Vec pos;
    Vec pos2;
    s16 sprs[3];
    s16 *state;
    u16 spr;
    u16 mot;
    s16 model;
    s16 shadow;
    s16 grp;
    s16 cur;
    s16 alpha;
    s32 step;
    s32 x;
    s32 i;

    state = HuPrcCurrentGet()->user_data;
    HmfLightDirSet(1, -21.0f, 235.0f, 181.0f);
    spr = InitEspriteSlot(espFileLoad(0x160024), 0, 0);
    espAttrSet(spr, 0x4000);
    espPosSet(spr, 160, 120);
    espPriSet(spr, 0xFFF0);
    staff_CameraFixedF = 1;
    staff_CameraFixedEye.x = -300.578f;
    staff_CameraFixedEye.y = 542.5f;
    staff_CameraFixedEye.z = 595.0f;
    staff_CameraFixedTarget.x = 10.3905f;
    staff_CameraFixedTarget.y = 0.0f;
    staff_CameraFixedTarget.z = 48.0235f;
    staff_CameraFov = 32.0f;
    Hu3DCamSetPerspective(0, staff_CameraFov, staff_CameraNear, staff_CameraFar);
    mot = MotionModelRead(0xA007D);
    model = ModelRead3(0xA0075, 0x2A9);
    Hu3DModelDynamicFree(model);
    Hu3DModelScaleSet(model, 0.6f, 0.6f, 0.6f);
    HuPrcVSleep();
    Hu3DMotionCopy(model, mot);
    Hu3DMotionAttrChange(model, 2, 2);
    shadow = ModelRead3(9, 0x299);
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(shadow, 4, 0);
    pos = staff_TumbleStartPos;
    Hu3DModelPosSet(model, pos.x, pos.y + 22.0f, pos.z);
    staff_ShadowPlace(shadow, &pos);
    for (i = 0; i < 3; i++) {
        sprs[i] = espFileLoad(staff_EndSprList[i]);
    }
    grp = HuSprGrpCreate(3, 0);
    for (x = 268, i = 0; i < 3; i++, x += 12) {
        HuSprAlphaSet(grp, i, 0);
        HuSprAttrReset(grp, i, 0xFFFF);
        HuSprAttrSet(grp, i, 0x9000);
        HuSprScaleSet(grp, i, 1.0f, 1.0f);
        HuSprResSet(grp, i, sprs[i], 0);
        HuSprAnmModeSet(grp, i, 0);
        HuSprPriSet(grp, i, 400);
        HuSprPosSet(grp, i, x, 214);
    }
    *state = 0;
    cur = 0;
    while (TRUE) {
        if (cur != *state) {
            if (*state == 1) {
                Hu3DModelAttrChange(model, 4, 0);
                Hu3DModelAttrChange(shadow, 4, 0);
            }
            cur = *state;
        }
        if (cur == 1) {
            staff_TumbleDrop(model, shadow, &pos);
            for (i = 0; i < 3; i++) {
                HuSprAttrReset(grp, i, 0x8000);
                HuSprAlphaSet(grp, i, 0);
            }
            alpha = 0;
            step = 2;
            do {
                alpha += step;
                if (alpha >= 0x100) {
                    alpha = 0x100;
                    step = 0;
                }
                for (i = 0; i < 3; i++) {
                    HuSprAlphaSet(grp, i, alpha);
                }
                HuPrcVSleep();
            } while (step != 0);
            *state = 0;
        }
        HuPrcVSleep();
    }
}

// Create a firework and its process.
StaffFirework *staff_CreateFirework(s32 picture) {
    Process *process = omAddPrcObj(staff_FireworkProcess, 0x3F00, 0x2000, 0);
    StaffFireworkWork *work = HuMemAllocTag(sizeof(StaffFireworkWork), 0x7918);

    process->user_data = work;
    work->burstTime = 60;
    work->nextFlightTime = 60;
    work->target.x = 0.0f;
    work->target.y = 500.0f;
    work->target.z = 0.0f;
    work->start.x = 0.0f;
    work->start.y = 0.0f;
    work->start.z = 0.0f;
    work->picture = picture;
    work->flags = 0;
    return (StaffFirework *)work;
}

// Sets the picture of the next burst.
void staff_SetFireworkPicture(s32 *firework, s32 picture) {
    *firework = picture;
}

// Sets where it bursts.
void staff_SetFireworkTarget(StaffFirework *firework, f32 x, f32 y, f32 z) {
    firework->target.x = x;
    firework->target.y = y;
    firework->target.z = z;
}

// Sets where it launches from.
void staff_SetFireworkStart(StaffFirework *firework, f32 x, f32 y, f32 z) {
    firework->start.x = x;
    firework->start.y = y;
    firework->start.z = z;
}

// Sets how many frames the next flight takes.
void staff_SetFireworkFlightTime(StaffFirework *firework, s16 frames) {
    firework->nextFlightTime = frames;
}

// Replace the flags in the mask: 1 waiting to launch, 2 launch again without waiting, 4 end.
void staff_SetFireworkFlags(StaffFirework *firework, s32 mask, s32 value) {
    firework->flags = value | (firework->flags & ~mask);
}

// Returns the flags.
s16 staff_GetFireworkFlags(StaffFirework *firework) {
    return firework->flags;
}

// Sets how long the burst lasts.
void staff_SetFireworkBurstTime(StaffFirework *firework, s16 frames) {
    firework->burstTime = frames;
}
typedef struct StaffBurstBC {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 time;
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ f32 lifeTime;
    /* 0x0C */ char unk0C[0xC];
    /* 0x18 */ void (*hook)(s16);
    /* 0x1C */ char unk1C[0x3C];
    /* 0x58 */ StaffBurstParticle *particles;
} StaffBurstBC;
#define ST_ROT_X(x, y, z, a, vx, vy, vz) \
    (((x) * (x) + (1.0f - (x) * (x)) * cosdf(a)) * (vx) + ((x) * (y) * (1.0f - cosdf(a)) - (z) * sindf(a)) * (vy) + ((x) * (z) * (1.0f - cosdf(a)) + (y) * sindf(a)) * (vz))
#define ST_ROT_Y(x, y, z, a, vx, vy, vz) \
    (((x) * (y) * (1.0f - cosdf(a)) + (z) * sindf(a)) * (vx) + ((y) * (y) + (1.0f - (y) * (y)) * cosdf(a)) * (vy) + ((y) * (z) * (1.0f - cosdf(a)) - (x) * sindf(a)) * (vz))
#define ST_ROT_Z(x, y, z, a, vx, vy, vz) \
    (((x) * (z) * (1.0f - cosdf(a)) - (y) * sindf(a)) * (vx) + ((y) * (z) * (1.0f - cosdf(a)) + (x) * sindf(a)) * (vy) + ((z) * (z) + (1.0f - (z) * (z)) * cosdf(a)) * (vz))

// Flies with sparks, bursts, then waits or repeats.
void staff_FireworkProcess(void) {
    Vec pos;
    Vec prev;
    s16 model;
    s16 model2;
    s16 frame;
    s16 rot;
    StaffBurstBC *bc;
    StaffFireworkWork *work;
    HmfData *hmf;
    HmfModelData_Unk64_Unk60_Unk54_Struct *p;
    s16 i;
    s16 j;
    s16 n;
    f32 angle;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;
    f32 m;
    f32 s;
    f32 t;
    s32 ri;
    f32 ox;
    f32 oy;
    f32 oz;

    angle = 0.0f;
    work = HuPrcCurrentGet()->user_data;
    rot = 0;
    model = ModelRead3(0xB0034, 0x2A8);
    Hu3DModelObjAllAttrChange(model, 0x20000, 0x20000);
    hmf = HmfModelData[model].hmf;
    for (i = 0; i < hmf->unk10; i++) {
        n = hmf->unk60[i].unk22;
        p = hmf->unk60[i].unk54;
        for (j = 0; j < n; j++, p++) {
            p->unk00 |= 0x80;
        }
    }
    Hu3DModelRemakeStatic(model);
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelDynamicFree(model);
    HuParticleSetup(model, -1, 0, staff_UpdateBurst);
    HuParticleFlagSet(model, 8, 8);
    bc = (StaffBurstBC *)HmfModelData[model].unkBC;
    Hu3DModelAttrChange(model, 4, 4);
    model2 = ModelRead3(0xB0035, 0x2B9);
    Hu3DModelAttrChange(model2, 4, 4);
    Hu3DModelScaleSet(model2, 2.0f, 2.0f, 2.0f);
    Hu3DMotionSpeedSet(model2, 2.0f);
    while (TRUE) {
        if (work->flags & 4) {
            break;
        }
        if (work->flags & 1) {
            HuPrcVSleep();
            continue;
        }
        work->flags &= ~1;
        work->flyStart = work->start;
        work->flyTarget = work->target;
        work->flightTime = work->nextFlightTime;
        ri = (rand8() * 2) + 400;
        work->swayX = ri - ri / 2.0f;
        ri = (rand8() * 2) + 200;
        work->swayY = ri - ri / 2.0f;
        ri = (rand8() * 2) + 200;
        work->swayZ = ri - ri / 2.0f;
        work->swayPhase = (rand8() & 1) ? 180.0f : 0.0f;
        bc->lifeTime = work->burstTime;
        pos = work->flyStart;
        prev = pos;
        HuAudFXPlay(0x16F);
        Hu3DModelAttrChange(model, 4, 0);
        HuParticleCountSet(model, 0);
        bc->hook = staff_UpdateTrail;
        HuParticleFlagSet(model, 2, 0);
        for (frame = 0; frame <= work->flightTime; frame++) {
            HuPrcVSleep();
            prev = pos;
            dx = work->flyTarget.x - work->flyStart.x;
            dy = work->flyTarget.y - work->flyStart.y;
            dz = work->flyTarget.z - work->flyStart.z;
            s = sindf(90.0f / work->flightTime * frame);
            t = sindf(180.0f / work->flightTime * frame + work->swayPhase);
            pos.x = s * dx + work->flyStart.x + t * work->swayX;
            pos.y = s * dy + work->flyStart.y + t * work->swayY;
            pos.z = s * dz + work->flyStart.z + t * work->swayZ;
            rot += 5;
            if (rot > 360) {
                rot -= 360;
            }
            angle += 20.0f;
            if (angle > 360.0f) {
                angle -= 360.0f;
            }
            dx = prev.x - pos.x;
            dy = prev.y - pos.y;
            dz = prev.z - pos.z;
            len = HuSqrtf(dx * dx + dy * dy + dz * dz);
            if (len != 0.0f) {
                dx /= len;
                dy /= len;
                dz /= len;
                for (j = 0; j < 2; j++) {
                    ox = dx * (((rand8() * 15) >> 7) * 0.01f + 1.0f);
                    oy = dy * (((rand8() * 15) >> 7) * 0.01f + 1.0f);
                    oz = dz * (((rand8() * 15) >> 7) * 0.01f + 1.0f);
                    m = len * ((s32)((u32)(rand8() * 25) >> 7) * 0.01f);
                    ox *= m;
                    oy *= m;
                    oz *= m;
                    staff_EmitSpark(model, ox + pos.x, oy + pos.y, oz + pos.z, ox, oy, oz, 0xFF, 0xFF, 0xC0);
                }
                ox = ST_ROT_X(dx, dy, dz, angle, 0.0f, 1.0f, 0.0f);
                oy = ST_ROT_Y(dx, dy, dz, angle, 0.0f, 1.0f, 0.0f);
                oz = ST_ROT_Z(dx, dy, dz, angle, 0.0f, 1.0f, 0.0f);
                ox = (dx * 0.5f + ox * 0.5f) * len / 2.0f;
                oy = (dy * 0.5f + oy * 0.5f) * len / 2.0f;
                oz = (dz * 0.5f + oz * 0.5f) * len / 2.0f;
                staff_EmitSpark(model, pos.x, pos.y, pos.z, ox, oy, oz, 0xFF, 0x20, 0x20);
                ox = ST_ROT_X(dx, dy, dz, angle, 0.0f, -1.0f, 0.0f);
                oy = ST_ROT_Y(dx, dy, dz, angle, 0.0f, -1.0f, 0.0f);
                oz = ST_ROT_Z(dx, dy, dz, angle, 0.0f, -1.0f, 0.0f);
                ox = (dx * 0.5f + ox * 0.5f) * len / 2.0f;
                oy = (dy * 0.5f + oy * 0.5f) * len / 2.0f;
                oz = (dz * 0.5f + oz * 0.5f) * len / 2.0f;
                staff_EmitSpark(model, pos.x, pos.y, pos.z, ox, oy, oz, 0xFF, 0x40, 0);
            }
        }
        HuPrcSleep(15);
        Hu3DModelAttrChange(model, 4, 4);
        Hu3DMotionTimeSet(model2, 0.0f);
        Hu3DModelAttrChange(model2, 4, 0);
        Hu3DModelPosSet(model2, pos.x, pos.y, pos.z);
        HuPrcVSleep();
        HuAudFXPlay(0x170);
        staff_SetBurstPicture(model, work->picture);
        bc->hook = staff_UpdateBurst;
        HuParticleCountSet(model, 0);
        Hu3DModelAttrChange(model, 4, 0);
        Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
        HuParticleFlagSet(model, 2, 0);
        while (!(HuParticleFlagGet(model) & 2)) {
            HuPrcVSleep();
        }
        Hu3DModelAttrChange(model2, 4, 4);
        Hu3DModelAttrChange(model, 4, 4);
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        if (!(work->flags & 2)) {
            work->flags |= 1;
        }
        HuPrcVSleep();
    }
    Hu3DModelKill(model);
    Hu3DModelKill(model2);
    HuMemFree(work);
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

typedef struct StaffAimParticle {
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
    /* 0x24 */ f32 targetX;
    /* 0x28 */ f32 targetY;
    /* 0x2C */ f32 used;
} StaffAimParticle; // sizeof 0x30
typedef struct StaffAimBC {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 time;
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ f32 lifeTime;
    /* 0x0C */ char unk0C[0xC];
    /* 0x18 */ void (*hook)(s16);
    /* 0x1C */ char unk1C[0x3C];
    /* 0x58 */ StaffAimParticle *particles;
} StaffAimBC;
typedef struct StaffSprTex {
    /* 0x00 */ u16 *data;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
} StaffSprTex;

// Aims the burst particles at a picture's white pixels.
void staff_SetBurstPicture(s16 model, u32 file) {
    HuSprite *sp;
    u16 *pix;
    StaffAimParticle *p;
    s16 spr;
    s16 grp;
    s16 w;
    s16 h;
    s16 i;
    s16 x;
    s16 y;
    s16 n;
    s16 cnt;
    f32 spd;
    StaffAimBC *bc;

    spr = espFileLoad(file);
    grp = HuSprGrpCreate(1, 0);
    HuSprResSet(grp, 0, spr, 0);
    sp = HuSprGet(grp, 0);
    pix = ((StaffSprTex *)sp->unk_84->unk00)->data;
    w = ((StaffSprTex *)sp->unk_84->unk00)->w;
    h = ((StaffSprTex *)sp->unk_84->unk00)->h;
    for (i = 0, n = 0; i < w * h; i++) {
        if (*pix++ == 0xFFFF) {
            n++;
        }
    }
    pix = ((StaffSprTex *)sp->unk_84->unk00)->data;
    bc = (StaffAimBC *)HmfModelData[model].unkBC;
    cnt = HmfModelData[model].hmf->unk1A;
    p = bc->particles;
    for (y = 0, n = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            if (*pix++ == 0xFFFF && n < cnt) {
                p = &bc->particles[n];
                p->delay = rand8() & 0xF;
                p->targetX = (x - w / 2) * 12;
                p->targetY = (h / 2 - y) * 12;
                spd = 3.0f;
                p->used = 1.0f;
                p->size = spd;
                p->speed = (s32)((u32)(rand8() * 5) >> 7) * 0.1f + spd;
                n++;
                p++;
            }
        }
    }
    for (i = 0; i < cnt - n; i++) {
        p->size = p->used = p->x = p->y = p->z = 0.0f;
        p++;
    }
    HuSprGrpKill(grp);
    HuSprKill(spr);
}

typedef struct ParticleOwner {
    /* 0x00 */ char unk00[0x58];
    /* 0x58 */ Particle30 *list;
} ParticleOwner;

// Starts one spark in a free particle and returns it.
Particle30 *staff_EmitSpark(s16 model, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz, u8 r, u8 g, u8 b) {
    HmfData *hmf = HmfModelData[model].hmf;
    Particle30 *p = ((ParticleOwner *)HmfModelData[model].unkBC)->list;
    s16 count;
    s16 i;
    count = hmf->unk1A;
    for (i = 0; i < count; i++, p++) {
        if (p->life <= 0.0f) {
            p->pos.x = x;
            p->pos.y = y;
            p->pos.z = z;
            p->vel.x = vx;
            p->vel.y = vy;
            p->vel.z = vz;
            p->r = r;
            p->g = g;
            p->b = b;
            p->life = 2.0f;
            break;
        }
    }

    return p;
}

// Particle update: the picture opens, then falls and fades.
void staff_UpdateBurst(s16 model) {
    HmfData *h;
    StaffBurstBC *bc;
    StaffBurstParticle *p;
    StaffBurstParticle *src;
    StaffBurstParticle *dst;
    f32 a;
    s16 cnt;
    s16 i;
    s16 k;
    s16 n;
    u8 r;
    u8 g;
    u8 b;

    h = HmfModelData[model].hmf;
    bc = (StaffBurstBC *)HmfModelData[model].unkBC;
    cnt = h->unk1A;
    if (bc->time == 0) {
        bc->flags &= ~4;
        p = bc->particles;
        for (i = 0; i < cnt; i++, p++) {
            if (p->used > 0.0f) {
                p->size = 1.0f;
            }
        }
    }
    p = bc->particles;
    r = rand8() | 0x80;
    g = rand8() | 0x80;
    b = rand8() | 0x80;
    if (bc->time <= bc->lifeTime) {
        if (bc->time > 20) {
            for (k = 0; k < 2; k++) {
                src = &bc->particles[(rand8() * cnt) >> 8];
                if (src->used > 0.0f) {
                    dst = &bc->particles[(rand8() * cnt) >> 8];
                    if (dst->used <= 0.0f) {
                        dst->x = src->x;
                        dst->y = src->y;
                        dst->z = src->z;
                        dst->size = 1.0f;
                    }
                }
            }
        }
        for (i = 0; i < cnt; i++, p++) {
            if (p->size > 0.0f) {
                p->r = r;
                p->g = g;
                p->b = b;
                if (p->used > 0.0f) {
                    a = bc->time * p->speed;
                    if (a > 90.0f) {
                        a = 90.0f;
                    }
                    p->x = sindf(a) * p->targetX;
                    p->y = sindf(a) * p->targetY;
                    p->z = 0.0f;
                    p->size = ((bc->time + i) & 1) * 0.5f + 1.0f;
                } else {
                    p->y -= 10.0f;
                    p->size -= 0.04f;
                }
            } else {
                p->size = 0.0f;
            }
        }
    } else {
        i = 0;
        n = 0;
        for (; i < cnt; i++, p++) {
            if (p->size > 0.0f) {
                p->r = r;
                p->g = g;
                p->b = b;
                if (p->used > 0.0f) {
                    if (p->delay <= 0.0f) {
                        p->y -= p->speed * 5.0f;
                        p->size -= 0.02f;
                        if (p->size < 0.0f) {
                            p->size = 0.0f;
                        }
                    } else {
                        p->delay -= 1.0f;
                        p->size = ((bc->time + i) & 1) * 0.5f + 1.0f;
                    }
                } else {
                    p->y -= 10.0f;
                    p->size -= 0.04f;
                }
            } else {
                p->size = 0.0f;
                n++;
            }
        }
        if (n >= i) {
            bc->flags |= 2;
            return;
        }
    }
    bc->time++;
}

typedef struct StaffTrailSpark {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ f32 life;
    /* 0x0C */ Vec pos;
    /* 0x18 */ char unk18[0xC];
    /* 0x24 */ Vec vel;
} StaffTrailSpark; // sizeof 0x30
typedef struct StaffTrailState {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 time;
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[0x52];
    /* 0x58 */ StaffTrailSpark *sparks;
} StaffTrailState;

// Particle update: trail sparks fall and fade.
void staff_UpdateTrail(s16 modelId) {
    StaffTrailState *st;
    u16 n;
    HmfData *hmf;
    StaffTrailSpark *p;
    s16 i;

    hmf = HmfModelData[modelId].hmf;
    st = (StaffTrailState *)HmfModelData[modelId].unkBC;
    n = hmf->unk1A;
    if (st->time == 0) {
        st->flags &= ~4;
        p = st->sparks;
        for (i = 0; i < (s16)n; i++, p++) {
            p->life = p->pos.x = p->pos.y = p->pos.z = 0.0f;
        }
        st->time++;
    }
    p = st->sparks;
    for (i = 0; i < (s16)n; i++, p++) {
        if (p->life > 0.0f) {
            p->pos.x += p->vel.x;
            p->pos.y += p->vel.y;
            p->pos.z += p->vel.z;
            p->pos.y -= 5.0f;
            p->life -= 0.05f;
        } else {
            p->life = 0.0f;
        }
    }
}

// Create the spiral spark process. The three values set here are the point it circles.
void staff_CreateSpiralSparks(void) {
    Process *process = omAddPrcObj(staff_SpiralSparksProcess, 0x3F00, 0x2000, 0);
    StaffSpiralWork *work = HuMemAllocTag(sizeof(StaffSpiralWork), 0x7918);

    process->user_data = work;
    work->startX = 0;
    work->startY = 100.0f;
    work->startZ = 0;
}

typedef struct StaffColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} StaffColor;
extern StaffColor staff_FireworkColorList[];

// Process: two spark trails circling a point.
void staff_SpiralSparksProcess(void) {
    s16 rot[2];
    Vec pos[2];
    Vec prev[2];
    f32 angle[2];
    f32 tilt[2];
    StaffFireworkWork *work;
    StaffBurstBC *bc;
    HmfData *hmf;
    HmfModelData_Unk64_Unk60_Unk54_Struct *p;
    Particle30 *part;
    s16 model;
    s16 i;
    s16 j;
    s16 n;
    s16 c;
    f32 s;
    f32 t;
    f32 a;
    f32 tc;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;
    f32 ox;
    f32 oy;
    f32 oz;

    work = HuPrcCurrentGet()->user_data;
    model = ModelRead3(0xB0034, 0x6A8);
    Hu3DModelObjAllAttrChange(model, 0x20000, 0x20000);
    hmf = HmfModelData[model].hmf;
    for (i = 0; i < hmf->unk10; i++) {
        n = hmf->unk60[i].unk22;
        p = hmf->unk60[i].unk54;
        for (j = 0; j < n; j++, p++) {
            p->unk00 |= 0x80;
        }
    }
    Hu3DModelRemakeStatic(model);
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelDynamicFree(model);
    HuParticleSetup(model, -1, 0, staff_UpdateBurst);
    HuParticleFlagSet(model, 8, 8);
    bc = (StaffBurstBC *)HmfModelData[model].unkBC;
    Hu3DModelAttrChange(model, 4, 4);
    Hu3DModelAttrChange(model, 4, 0);
    HuParticleCountSet(model, 0);
    bc->hook = staff_UpdateTrail;
    HuParticleFlagSet(model, 2, 0);
    work->flyStart = work->start;
    pos[0].x = sindf(0.0f) * 150.0f + work->flyStart.x;
    pos[0].y = work->flyStart.y;
    pos[0].z = cosdf(0.0f) * 150.0f + work->flyStart.z;
    prev[0] = pos[0];
    tilt[0] = angle[0] = 0.0f;
    rot[0] = 0;
    pos[1].x = sindf(180.0f) * 150.0f + work->flyStart.x;
    pos[1].y = work->flyStart.y;
    pos[1].z = cosdf(180.0f) * 150.0f + work->flyStart.z;
    prev[1] = pos[1];
    tilt[1] = angle[1] = 180.0f;
    rot[1] = 180;
    while (TRUE) {
        HuPrcVSleep();
        for (j = 0; j < 2; j++) {
            prev[j] = pos[j];
            dx = sindf(rot[j]) * 150.0f;
            dz = cosdf(rot[j]) * 150.0f;
            t = sindf(tilt[j]) * 10.0f;
            pos[j].x = dx * cosdf(t) + work->flyStart.x;
            pos[j].y = dx * -sindf(t) + work->flyStart.y;
            pos[j].z = dz + work->flyStart.z;
            rot[j] += 5;
            if (rot[j] > 360) {
                rot[j] -= 360;
            }
            angle[j] += 20.0f;
            if (angle[j] > 360.0f) {
                angle[j] -= 360.0f;
            }
            tilt[j] += 1.0f;
            if (tilt[j] > 360.0f) {
                tilt[j] -= 360.0f;
            }
            dx = prev[j].x - pos[j].x;
            dy = prev[j].y - pos[j].y;
            dz = prev[j].z - pos[j].z;
            len = HuSqrtf(dx * dx + dy * dy + dz * dz);
            if (len == 0.0f) {
                continue;
            }
            dx /= len;
            dy /= len;
            dz /= len;
            t = angle[j];
            ox = dx * dy * (1.0f - cosdf(t)) - dz * sindf(t);
            oy = dy * dy + (1.0f - dy * dy) * cosdf(t);
            oz = dy * dz * (1.0f - cosdf(t)) + dx * sindf(t);
            ox = (dx * 0.7f + ox * 0.3f) * len * 0.7f;
            oy = (dy * 0.7f + oy * 0.3f) * len * 0.7f;
            oz = (dz * 0.7f + oz * 0.3f) * len * 0.7f;
            c = rand8() & 3;
            part = staff_EmitSpark(model, pos[j].x, pos[j].y, pos[j].z, ox, oy, oz, staff_FireworkColorList[c].r, staff_FireworkColorList[c].g, staff_FireworkColorList[c].b);
            part->life = 1.0f;
            ox = -(dx * dy * (1.0f - cosdf(t)) - dz * sindf(t));
            oy = -(dy * dy + (1.0f - dy * dy) * cosdf(t));
            oz = -(dy * dz * (1.0f - cosdf(t)) + dx * sindf(t));
            ox = (dx * 0.7f + ox * 0.3f) * len * 0.7f;
            oy = (dy * 0.7f + oy * 0.3f) * len * 0.7f;
            oz = (dz * 0.7f + oz * 0.3f) * len * 0.7f;
            c = rand8() & 3;
            part = staff_EmitSpark(model, pos[j].x, pos[j].y, pos[j].z, ox, oy, oz, staff_FireworkColorList[c].r, staff_FireworkColorList[c].g, staff_FireworkColorList[c].b);
            part->life = 1.0f;
        }
    }
}

const char staff_CastFaceNameDaisy[] = "c301l_0_DEF";

const char staff_CastFaceNameWaluigi[] = "c300l_0_DEF";

const char staff_CastFaceNameDk[] = "c005l_0_DEF";

const char staff_CastFaceNameWario[] = "c004l_0_DEF";

const char staff_CastFaceNameYoshi[] = "c003l_0_DEF";

const char staff_CastFaceNamePeach[] = "c002l_0_DEF";

const char staff_CastFaceNameLuigi[] = "c001l_0_DEF";

const char staff_CastFaceNameMario[] = "c000l_0_DEF";
