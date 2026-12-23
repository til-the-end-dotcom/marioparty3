#include "common.h"
#include "../ovl_81_name/ovl_81.h"
#include "staff.h"
void HuParticleSetup(s16, s32, s32, void (*)(s16));
void HuParticleFlagSet(s16, s32, s32);
s32 HuParticleFlagGet(s16);
void HuParticleCountSet(s16, s32);
void staff_SetBurstPicture(s16, u32);
void staff_EmitSpark(s16, f32, f32, f32, f32, f32, f32, s32, s32, s32);
void staff_UpdateBurst(s16);
void staff_UpdateTrail(s16);

typedef struct SplinePath {
    s16 n;
    s16 flags;
    s32 unk4;
    Vec *pos;
    f32 (*time)[2];
} SplinePath;
f32 HuCurveInterp(f32 *, f32 *, f32);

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
void staff_YoshiMove(s16 *, f32 *, f32 *, StaffCast *);
void staff_FlyerMove(StaffFlyer *);
void staff_FlyerCreate(StaffFlyer *);
void staff_CastCreate(StaffCast *);
extern f32 staff_CameraFov;
extern s8 staff_CameraFixedF;
extern StaffModelDef staff_CastSceneModelList[];
extern Vec staff_CameraFixedTarget;
extern Vec staff_CameraFixedEye;
extern f32 staff_CameraFar;
extern f32 staff_CameraNear;
extern s32 staff_RandSeed;

typedef struct StaffPathHeader {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void *segs;
} StaffPathHeader;

typedef struct StaffSpiralWork {
    char unk_00[0x18];
    s32 startX;
    f32 startY;
    s32 startZ;
    char unk_24[0x28];
} StaffSpiralWork;
void staff_SpiralSparksProcess(void);

typedef struct StaffSprEntry {
    /* 0x00 */ void *pos;
    /* 0x04 */ void *speed;
    /* 0x08 */ void *baseSpeed;
    /* 0x0C */ s16 group;
    /* 0x0E */ s16 sprite;
    /* 0x10 */ char unk10[4];
} StaffSprEntry; // sizeof 0x14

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
u32 staff_RandMod(u32 max);
typedef struct StaffMes {
    /* 0x00 */ char unk00[0x20];
    /* 0x20 */ s16 group[0x2C];
} StaffMes; // sizeof 0x78

extern s32 staff_CameraDefStart[];
extern s16 staff_ExitWipeType;
extern s16 staff_ExitRequestF;
void staff_CameraSet(s32 *);
void staff_PageSprCreate(s32, s32);
void staff_PageSprKill(s16 type);
void staff_DecorProc(void);
void staff_PathModelProc(void);
void staff_CreditsPageProc(void);
void staff_CircleModelsProc(void);
void staff_CreditsFireworkProc(void);
void staff_CastSceneProc(void);
void staff_EndingSceneProc(void);

// Process: run the whole credits. part[] tells each process what to do: 0 the background,
// 1 the model on a path, 2 the pages of names, 3 Tumble and the Star, 4 fireworks, 5 the scene
// with the characters, 6 the closing screen.
void staff_CreditsProc(void) {
    StaffMes mes;
    s16 part[7];
    s16 title;
    s16 t;
    s32 i;

    D_800CD280_main = 1;
    staff_CameraSet(staff_CameraDefStart);
    staff_PageSprCreate(0, 6);
    staff_PageSprCreate(1, 12);
    part[0] = 0;
    omAddPrcObj(staff_DecorProc, 0x4200, 0x800, 0)->user_data = &part[0];
    part[1] = 0;
    omAddPrcObj(staff_PathModelProc, 0x4000, 0, 0)->user_data = &part[1];
    part[2] = 0;
    omAddPrcObj(staff_CreditsPageProc, 0x4000, 0, 0)->user_data = &part[2];
    part[3] = 0;
    omAddPrcObj(staff_CircleModelsProc, 0x4000, 0, 0)->user_data = &part[3];
    part[4] = 0;
    omAddPrcObj(staff_CreditsFireworkProc, 0x1000, 0, 0)->user_data = &part[4];
    title = mes.group[GMesStrCreateFirst((char *)&mes, "MARIO PARTY 3 STAFF", 0, -1, -1)];
    HuSprPosSet(title, 0, 160, 120);
    for (i = 1; i < 20; i++) {
        HuSprAlphaSet(title, i, 0);
        HuSprAttrSet(title, i, 0x8000);
    }
    WipeCreateIn(staff_ExitWipeType, 16);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    HuAudSeqPlay(6);
    part[4] = 1;
    for (t = 30; t != 0; t--) {
        HuPrcVSleep();
    }
    for (i = 1; i < 20; i++) {
        HuSprAttrReset(title, i, 0x8000);
    }
    for (t = 0x40; t <= 0x100; t += 0x40) {
        for (i = 1; i < 20; i++) {
            HuSprAlphaSet(title, i, t);
        }
        HuPrcVSleep();
    }
    part[4] = 2;
    for (t = 180; t != 0; t--) {
        HuPrcVSleep();
    }
    for (t = 0xF0; t >= 0; t -= 0x10) {
        for (i = 1; i < 20; i++) {
            HuSprAlphaSet(title, i, t);
        }
        HuPrcVSleep();
    }
    GMesKillAllSpr((char *)&mes);
    part[0] = 2;
    HuPrcVSleep();
    part[3] = 1;
    while (part[3] >= 0) {
        HuPrcVSleep();
    }
    part[1] = 1;
    part[0] = 1;
    for (t = 120; t != 0; t--) {
        HuPrcVSleep();
    }
    part[2] = 1;
    while (part[2] != 0) {
        HuPrcVSleep();
    }
    part[1] = 2;
    HuAudFXPlay(0x229);
    HuAudSeqFadeOut(240);
    for (t = 75; t != 0; t--) {
        HuPrcVSleep();
    }
    WipeColorSet(0, 0, 0);
    WipeCreateOut(11, 4);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    staff_PageSprKill(0);
    staff_PageSprKill(1);
    part[1] = -1;
    part[0] = -1;
    HuPrcSleep(2);
    part[5] = 1;
    omAddPrcObj(staff_CastSceneProc, 0x4000, 0x1800, 0)->user_data = &part[5];
    while (part[5] != 0) {
        HuPrcVSleep();
    }
    HuAudSeqPlay(0x4E);
    WipeCreateIn(11, 4);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    for (t = 180; t != 0; t--) {
        HuPrcVSleep();
    }
    HuAudSeqFadeOut(0x4A);
    WipeCreateOut(11, 0x18);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    part[5] = -1;
    part[6] = 1;
    omAddPrcObj(staff_EndingSceneProc, 0x4000, 0x1000, 0)->user_data = &part[6];
    while (part[6] != 0) {
        HuPrcVSleep();
    }
    WipeCreateIn(11, 0x18);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    part[6] = 1;
    HuAudFXPlay(0x22A);
    while (part[6] != 0) {
        HuPrcVSleep();
    }
    while (1) {
        if ((D_800D5558_main[0] & 0xD000) || (D_800D5558_main[1] & 0xD000) || (D_800D5558_main[2] & 0xD000) ||
            (D_800D5558_main[3] & 0xD000)) {
            break;
        }
        HuPrcVSleep();
    }
    staff_ExitRequestF = 1;
    while (1) {
        HuPrcVSleep();
    }
}

void staff_SetFireworkTarget(StaffFirework *firework, f32 x, f32 y, f32 z);
void staff_SetFireworkStart(StaffFirework *firework, f32 x, f32 y, f32 z);
void staff_SetFireworkFlightTime(StaffFirework *firework, s16 frames);

// Give a firework a random start, target and flight time.
void staff_FireworkRandomize(StaffFirework *obj, s32 index) {
    u32 rand;
    s32 x;
    s32 y;

    rand = staff_RandUpdate();
    x = (rand & 0xFF) - 0x80;
    y = -500 - ((rand >> 8) & 0xFF);
    staff_SetFireworkStart(obj, x, y, 0.0f);
    x = staff_RandMod(100) + index * 500 - 550;
    y = (staff_RandUpdate() & 0x3F) + 218;
    staff_SetFireworkTarget(obj, x, y, (s32)staff_RandMod(500) - 800);
    staff_SetFireworkFlightTime(obj, staff_RandMod(60) + 30);
}

StaffFirework *staff_CreateFirework(s32 picture);
void staff_SetFireworkFlags(StaffFirework *firework, s32 mask, s32 value);
s16 staff_GetFireworkFlags(StaffFirework *firework);
extern s32 staff_FireworkFileList[];
extern u16 staff_FireworkSetNo;

// Process: launch sets of three fireworks during the credits.
void staff_CreditsFireworkProc(void) {
    StaffFirework *obj[4];
    s16 timer[3];
    s16 *flag;
    s32 i;
    u16 idx;
    s32 setNo;

    flag = HuPrcCurrentGet()->user_data;
    setNo = staff_FireworkSetNo;
    idx = setNo;
    if (idx >= 6) {
        idx = 0;
    }
    for (i = 0; i < 3; i++) {
        obj[i] = staff_CreateFirework(staff_FireworkFileList[(s16)idx]);
        staff_FireworkRandomize(obj[i], i);
        staff_SetFireworkFlags(obj[i], 1, 1);
        timer[i] = 0;
    } while (*flag >= 0) {
        switch (*flag) {
            case 0:
            break;
            case 1:
            for (i = 0; i < 3; i++) {
                timer[i] = 1;
            }
            timer[0] = 1;
            break;
            case 2:
            for (i = 0; i < 3; i++) {
                staff_SetFireworkFlags(obj[i], 4, 4);
            }
            *flag = -1;
            break;
        }
        if (*flag == 1) {
            for (i = 0; i < 3; i++) {
                if (timer[i] != 0) {
                    if (--timer[i] == 0) {
                        staff_SetFireworkFlags(obj[i], 1, 0);
                    }
                } else if (staff_GetFireworkFlags(obj[i]) & 1) {
                    timer[i] = (rand8() & 0xF) + 1;
                }
            }
        }
        HuPrcVSleep();
    }
    omDelPrcObj(0);
    while (1) {
        HuPrcVSleep();
    }
}
