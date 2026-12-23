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
    /* 0x10 */ s16 count;
    /* 0x12 */ char unk12[2];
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

typedef struct StaffSparkPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} StaffSparkPos;
void *HuMemAllocTag(s32, s16);
extern s32 staff_SparkleSprList[];
extern u8 staff_SparkleNumList[];
extern u16 staff_SparklePrioList[];
extern f32 staff_SparkleSpeedList[];

// Create the four rows of sparkle sprites.
StaffSprEntry *staff_SparkleCreate(void) {
    StaffSprEntry *entries;
    StaffSprEntry *entry;
    StaffSparkPos *pos;
    f32 *speed;
    f32 *baseSpeed;
    f32 fall;
    f32 step;
    s16 i;
    s16 group;
    s16 sprite;
    u16 prio;
    s16 count;
    s16 j;
    s32 x;
    s32 y;
    u8 r;
    u8 g;
    u8 b;
    u32 rand;

    entries = HuMemAllocTag(sizeof(StaffSprEntry) * 4, 0x7918);
    memset(entries, 0, sizeof(StaffSprEntry) * 4);
    for (i = 0, entry = entries; i < 4; i++, entry++) {
        count = staff_SparkleNumList[i];
        pos = HuMemAllocTag(count * sizeof(StaffSparkPos), 0x7918);
        speed = HuMemAllocTag(count * sizeof(f32), 0x7918);
        baseSpeed = HuMemAllocTag(count * sizeof(f32), 0x7918);
        group = HuSprGrpCreate(count, 0);
        sprite = espFileLoad(staff_SparkleSprList[i]);
        prio = staff_SparklePrioList[i];
        entry->pos = pos;
        entry->group = group;
        entry->sprite = sprite;
        entry->speed = speed;
        entry->baseSpeed = baseSpeed;
        entry->count = count;
        fall = staff_SparkleSpeedList[i];
        for (j = 0; j < count; j++, pos++, speed++, baseSpeed++) {
            HuSprAlphaSet(group, j, 0x100);
            HuSprAttrReset(group, j, 0xFFFF);
            HuSprAttrSet(group, j, 0x5000);
            HuSprScaleSet(group, j, 1.0f, 1.0f);
            HuSprAnmModeSet(group, j, 0);
            HuSprResSet(group, j, sprite, 0);
            HuSprPriSet(group, j, prio);
            rand = staff_RandUpdate();
            r = rand | 0xC0;
            rand >>= 7;
            g = rand | 0xC0;
            rand >>= 7;
            b = rand | 0xC0;
            HuSprColorSet(group, j, r, g, b);
            rand = staff_RandUpdate() & 0x7FFFFFFF;
            x = rand % 320;
            rand >>= 6;
            y = rand % 304 - 64;
            pos->x = x;
            pos->y = y;
            HuSprPosSet(group, j, x, y);
            *speed = 0.0f;
            step = fall / 16.0f;
            rand >>= 6;
            x = (rand & 3) - 1;
            *baseSpeed = fall + step * x;
        }
    }
    return entries;
}

// Free the sparkle sprites.
void staff_SparkleKill(StaffSprEntry *entries) {
    StaffSprEntry *entry;
    s32 i;

    for (i = 0, entry = entries; i < 4; i++, entry++) {
        HuSprGrpKill(entry->group);
        HuSprKill(entry->sprite);
        HuMemFree(entry->pos);
        HuMemFree(entry->speed);
        HuMemFree(entry->baseSpeed);
    }
    HuMemFree(entries);
}

typedef struct StaffScale14 {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ f32 *speed;
    /* 0x08 */ f32 *baseSpeed;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ u16 count;
} StaffScale14;

// Set every sparkle's falling speed to its base speed times a factor.
void staff_SparkleSpeedScale(StaffScale14 *entry, f32 scale) {
    s16 i;
    s16 j;
    u16 count;
    f32 *dst;
    f32 *src;

    for (i = 0; i < 4; i++, entry++) {
        dst = entry->speed;
        src = entry->baseSpeed;
        count = entry->count;
        for (j = 0; j < (s16)count; j++, dst++, src++) {
            *dst = scale * *src;
        }
    }
}

typedef struct StaffSprRow {
    /* 0x00 */ StaffSparkPos *pos;
    /* 0x04 */ f32 *speed;
    /* 0x08 */ char baseSpeed[4];
    /* 0x0C */ s16 group;
    /* 0x0E */ char unk0E[2];
    /* 0x10 */ s16 count;
    /* 0x12 */ char unk12[2];
} StaffSprRow; // sizeof 0x14

// Move the sparkles down and restart the ones that leave the screen.
void staff_SparkleMove(StaffSprRow *rows) {
    StaffSprRow *row;
    s16 i;
    s16 j;
    StaffSparkPos *pos;
    f32 *speed;
    s16 group;
    s16 count;
    s16 x;
    u32 rand;

    for (i = 0, row = rows; i < 4; i++, row++) {
        speed = row->speed;
        group = row->group;
        pos = row->pos;
        for (j = 0, count = row->count; j < count; j++, pos++, speed++) {
            pos->y += *speed;
            if (pos->y >= 240.0f) {
                rand = staff_RandUpdate() & 0x7FFFFFFF;
                if (i == 0) {
                    x = rand % 160;
                    rand >>= 5;
                    x += rand % 160;
                    pos->x = x;
                } else {
                    pos->x = rand % 320;
                }
                rand >>= 6;
                pos->y = -(s32)(rand & 0x1F);
            }
            HuSprPosSet(group, j, pos->x, pos->y);
        }
    }
}

const s32 pad_80111228_staff[2] = { 0, 0 };

// Make the sparkles twinkle: dim one in sixteen, each frame at random.
void staff_SparkleTwinkle(StaffSprRow *rows) {
    StaffSprRow *row;
    u32 bits = 0;
    s16 left = 0;
    s16 i;
    s16 j;
    u16 attr;
    u32 nibble;
    s16 group;
    s16 count;

    for (i = 0, row = rows; i < 4; i++, row++) {
        group = row->group;
        count = row->count;
        for (j = 0; j < count; j++) {
            if ((left -= 4) < 0) {
                left = 31;
                bits = staff_RandUpdate();
            }
            nibble = bits & 0xF;
            bits >>= 4;
            attr = 0x100;
            if (nibble == 0) {
                attr = 0xB4;
            }
            HuSprAlphaSet(group, j, attr);
        }
    }
}

typedef struct StaffSprPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} StaffSprPos;
void espTPLvlSet(u16, s16);
void espAttrSet(u16, s32);
void espColorSet(u16, s32, s32, s32);
extern s16 staff_ScenerySpeedList[];
extern u16 staff_SceneryPrioList[];
extern StaffSprPos staff_SceneryPosList[];
extern s32 staff_ScenerySprList[];
extern s32 staff_DropSprList[];

// Process: the background. At state 1 the night sky fades away, the castle and trees sink out of
// view, and sparkles and two falling pictures start to move.
void staff_DecorProc(void) {
    s16 scenerySpr[3];
    s16 sceneryFile[3];
    s16 unused[3]; /* never used, but needed for the stack layout to match */
    s16 sceneryX[3];
    f32 sceneryY[3];
    s16 dropSpr[2];
    s16 dropFile[2];
    s16 dropWait[2];
    StaffSprPos drop[2];
    s16 *state;
    StaffSprEntry *sparkles;
    f32 fallScale;
    f32 fallScaleStep;
    f32 skyAlpha;
    f32 skyAlphaStep;
    f32 scrollScale;
    f32 scrollScaleStep;
    s16 active;
    s16 skyFile;
    s16 sky;
    s16 skyOn;
    s16 sceneryOn;
    s16 prev;
    s16 cur;
    s16 count;
    s16 slot;
    s32 i;

    state = HuPrcCurrentGet()->user_data;
    sparkles = staff_SparkleCreate();
    for (i = 0; i < 2; i++) {
        dropFile[i] = espFileLoad(staff_DropSprList[i]);
        dropSpr[i] = InitEspriteSlot(dropFile[i], 0, 0);
        espColorSet(dropSpr[i], 255, 255, 255);
        espAttrSet(dropSpr[i], 0x4000);
        espDispOff(dropSpr[i]);
        dropWait[i] = (rand8() & 0x7F) + 120;
    }
    espColorSet(dropSpr[1], 255, 200, 200);
    skyFile = espFileLoad(0x16001A);
    sky = InitEspriteSlot(skyFile, 0, 0);
    espAttrSet(sky, 0x4000);
    espPosSet(sky, 160, 120);
    espPriSet(sky, 0xFFF0);
    skyOn = TRUE;
    for (i = 0; i < 3; i++) {
        sceneryFile[i] = espFileLoad(staff_ScenerySprList[i]);
        scenerySpr[i] = count = InitEspriteSlot(sceneryFile[i], 0, 0);
        espPriSet(count, staff_SceneryPrioList[i]);
        sceneryX[i] = staff_SceneryPosList[i].x;
        sceneryY[i] = staff_SceneryPosList[i].y;
        espPosSet(count, sceneryX[i], sceneryY[i]);
    }
    sceneryOn = TRUE;
    fallScaleStep = skyAlphaStep = scrollScaleStep = 0.0f;
    active = FALSE;
    prev = *state;
    while (prev >= 0) {
        cur = *state;
        if (prev != cur) {
            switch (cur) {
                case -1:
                    prev = -1;
                    continue;
                case 0:
                    break;
                case 1:
                    active = TRUE;
                    fallScaleStep = 1.0f / 120.0f;
                    fallScale = 0.0f;
                    *state = 0;
                    if (skyOn) {
                        skyAlpha = 256.0f;
                        skyAlphaStep = -256.0f / 480.0f;
                    }
                    if (sceneryOn) {
                        scrollScaleStep = 1.0f / 120.0f;
                        scrollScale = 0.0f;
                    }
                    break;
                case 2:
                    for (i = 0; i < 3; i++) {
                        espAttrSet(scenerySpr[i], 0x4000);
                    }
                    break;
            }
            prev = *state;
        }
        if (fallScaleStep != 0.0f) {
            fallScale += fallScaleStep;
            if (fallScale >= 1.0f) {
                fallScale = 1.0f;
                fallScaleStep = 0.0f;
            } else if (fallScale <= 0.0f) {
                fallScale = 0.0f;
                fallScaleStep = 0.0f;
                active = FALSE;
            }
            staff_SparkleSpeedScale((StaffScale14 *)sparkles, fallScale);
        }
        if (active) {
            staff_SparkleMove((StaffSprRow *)sparkles);
            for (i = 0; i < 2; i++) {
                if (--dropWait[i] == 0) {
                    espDispOn(dropSpr[i]);
                    cur = staff_RandMod(160);
                    cur += staff_RandMod(160);
                    drop[i].x = cur;
                    drop[i].y = -128;
                    espPosSet(dropSpr[i], drop[i].x, drop[i].y);
                } else if (dropWait[i] < 0) {
                    drop[i].y += 8;
                    espPosSet(dropSpr[i], drop[i].x, drop[i].y);
                    if (drop[i].y > 240) {
                        espDispOff(dropSpr[i]);
                        dropWait[i] = (rand8() & 0x7F) + 1;
                    }
                }
            }
        }
        staff_SparkleTwinkle((StaffSprRow *)sparkles);
        if (skyOn) {
            if (skyAlphaStep != 0.0f) {
                skyAlpha += skyAlphaStep;
                if (skyAlpha <= 0.0f) {
                    skyAlpha = 0.0f;
                    skyAlphaStep = 0.0f;
                }
                espTPLvlSet(sky, skyAlpha);
                if (skyAlpha == 0.0f) {
                    espKill(sky);
                    HuSprKill(skyFile);
                    skyFile = sky = -1;
                    skyOn = FALSE;
                }
            }
        }
        if (sceneryOn) {
            if (scrollScaleStep != 0.0f) {
                scrollScale += scrollScaleStep;
                if (scrollScale >= 1.0f) {
                    scrollScale = 1.0f;
                }
                count = 3;
                for (i = 0; i < 3; i++) {
                    if (sceneryY[i] < 304.0f) {
                        sceneryY[i] += scrollScale * staff_ScenerySpeedList[i];
                        espPosSet(scenerySpr[i], sceneryX[i], sceneryY[i]);
                    } else {
                        count--;
                        if (scenerySpr[i] >= 0) {
                            espKill(scenerySpr[i]);
                            HuSprKill(sceneryFile[i]);
                            scenerySpr[i] = sceneryFile[i] = -1;
                        }
                    }
                }
                if (count == 0) {
                    sceneryOn = FALSE;
                }
            }
        }
        HuPrcVSleep();
    }
    staff_SparkleKill(sparkles);
    for (i = 0; i < 2; i++) {
        espKill(dropSpr[i]);
        HuSprKill(dropFile[i]);
    }
    *state = 0;
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

typedef struct PathSeg {
    f32 start;
    f32 end;
} PathSeg;
typedef struct PathInfo {
    s16 count;
    s16 flags;
    s32 unk4;
    Vec *pts;
    PathSeg *segs;
} PathInfo;
