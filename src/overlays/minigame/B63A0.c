#include "common.h"

// Shared minigame code: player actions (jump, attack, land, get hit). Each one first calls an optional
// per-minigame callback; a callback that returns 1 replaces the default behaviour.

typedef struct MinigameE4510Work {
    /* 0x000 */ char unk000[0x144];
    /* 0x144 */ s32 (*canHitFunc)(void);
} MinigameE4510Work;

typedef struct MinigameCbWork {
    /* 0x000 */ char unk000[0x140];
    /* 0x140 */ s32 (*punchHitFunc)(void);
} MinigameCbWork;
void MgPlayerPunchHitCheck(omObjData *, f32, f32, f32);

typedef struct MinigameCb128Work {
    /* 0x000 */ char unk000[0x128];
    /* 0x128 */ s32 (*actionFunc)(void);
} MinigameCb128Work;
void MgPlayerHitDownUpdate(omObjData *);

typedef struct MinigameActorWork {
    /* 0x000 */ char unk000[0x50];
    /* 0x050 */ u16 flags;
    /* 0x052 */ char unk052[0xCE];
    /* 0x120 */ s32 (*landFunc)(omObjData *, s32);
} MinigameActorWork;
void MgPlayerEffectPlay(omObjData *, u8, f32, f32, f32, f32, f32);

typedef struct MinigameActionWork {
    /* 0x000 */ char unk000[0x34];
    /* 0x034 */ f32 height;
    /* 0x038 */ f32 velY;
    /* 0x03C */ f32 angle;
    /* 0x040 */ f32 speed;
    /* 0x044 */ char unk044[4];
    /* 0x048 */ f32 radius;
    /* 0x04C */ char unk04C[4];
    /* 0x050 */ u16 flags;
    /* 0x052 */ char unk052[2];
    /* 0x054 */ s8 touching;
    /* 0x055 */ char unk055[4];
    /* 0x059 */ s8 player;
    /* 0x05A */ char unk05A[0x12];
    /* 0x06C */ f32 reach;
    /* 0x070 */ f32 hitRadius;
    /* 0x074 */ char unk074[0x18];
    /* 0x08C */ f32 ceilingY;
    /* 0x090 */ char unk090[0x20];
    /* 0x0B0 */ f32 squeezeScale;
    /* 0x0B4 */ char unk0B4[0xC];
    /* 0x0C0 */ s16 dizzyTimer;
    /* 0x0C2 */ char unk0C2;
    /* 0x0C3 */ s8 hitByPlayer;
    /* 0x0C4 */ char unk0C4[0x48];
    /* 0x10C */ s32 (*jumpFunc)(void);
    /* 0x110 */ s32 (*standFunc)(omObjData *, s32);
    /* 0x114 */ s32 (*ceilingFunc)(omObjData *, f32 *);
    /* 0x118 */ s32 (*hipDropFunc)(omObjData *);
    /* 0x11C */ s32 (*stompedFunc)(omObjData *, s32);
    /* 0x120 */ char unk120[4];
    /* 0x124 */ s32 (*punchFunc)(void);
    /* 0x128 */ char unk128[4];
    /* 0x12C */ s32 (*aFunc)(omObjData *);
    /* 0x130 */ s32 (*bFunc)(omObjData *);
    /* 0x134 */ s32 (*swingDownFunc)(omObjData *, f32 *, f32 *, f32 *);
    /* 0x138 */ s32 (*swingRoundFunc)(omObjData *, f32 *, f32 *, f32 *);
    /* 0x13C */ s32 (*airAttackFunc)(void);
    /* 0x140 */ char unk140[8];
    /* 0x148 */ s32 (*hitFunc)(omObjData *, omObjData *, f32, f32);
    /* 0x14C */ s32 (*shadowFunc)(omObjData *, f32 *, f32 *, f32 *, f32 *, Vec *);
} MinigameActionWork;
void MgPlayerJump(omObjData *, MinigameActionWork *);
void MgPlayerPunch(omObjData *, MinigameActionWork *);
void MgPlayerSePlay(MinigameActionWork *, s32);
void MgPlayerGrabEnd(omObjData *);
extern f32 D_800EB744_minigame;
extern f32 D_800EB76C_minigame;
extern f32 D_800EB770_minigame;
void MgPlayerThrow(omObjData *, f32);
f32 HuAngleWrap(f32);
extern f32 D_800EB760_minigame;
extern f32 D_800EB768_minigame;
extern u8 D_800EB739_minigame;
extern u16 D_800EC280_minigame;
extern omObjData *D_800EC598_minigame[];
s32 MgPlayerMotionSet(omObjData *, u16);
void MgPlayerSquashStart(omObjData *, s32);
f32 MgDirDot(f32, f32, f32, f32);
void MgShadowConform(s16, Vec *);

// A button on the ground: jump. While carrying an item with flag 0x40, swings it down instead
// (motion 35).
void MgPlayerButtonA(omObjData *obj, MinigameActionWork *work) {
    if (work->flags & 0x40) {
        if (work->velY == 1000.0f && (work->aFunc == NULL || work->aFunc(obj) != 1)) {
            MgPlayerMotionSet(obj, 0x23);
        }
    } else {
        MgPlayerJump(obj, work);
    }
}

// B button on the ground: punch. While carrying an item with flag 0x40, swings it round instead
// (motion 36).
void MgPlayerButtonB(omObjData *obj, MinigameActionWork *work) {
    if (work->flags & 0x40) {
        if (work->velY == 1000.0f && (work->bFunc == NULL || work->bFunc(obj) != 1)) {
            MgPlayerMotionSet(obj, 0x24);
        }
    } else {
        MgPlayerPunch(obj, work);
    }
}

// Starts a jump.
void MgPlayerJump(omObjData *obj, MinigameActionWork *work) {
    if (work->jumpFunc == NULL || work->jumpFunc() != 1) {
        if (work->squeezeScale == 1.0f && MgPlayerMotionSet(obj, 6) == 1) {
            work->velY = -D_800EB744_minigame;
            work->flags &= ~0x80;
            MgPlayerSePlay(work, 3);
        }
    }
}

extern f32 D_800EB764_minigame;
void MgStickSmoothReset(omObjData *obj);

// Starts idle or walking from the stick.
void MgPlayerStickAction(omObjData *obj, MinigameActionWork *work, s32 floor, s16 stickX, s16 stickY) {
    if (work->standFunc != NULL && work->standFunc(obj, floor) == 1) {
        return;
    }
    if (abs(stickX) < 8 && abs(stickY) < 8) {
        work->speed = D_800EB770_minigame;
        MgPlayerMotionSet(obj, 0x15);
        MgPlayerSePlay(work, 4);
        MgStickSmoothReset(obj);
    } else {
        MgPlayerMotionSet(obj, 1);
        work->speed = D_800EB764_minigame;
        MgPlayerSePlay(work, 1);
    }
}

// Z button in the air: ground pound (motion 8). A player holding something lets go of it.
void MgPlayerHipDrop(omObjData *obj, MinigameActionWork *work) {
    s32 r = MgPlayerMotionSet(obj, 8);

    if (r == 1 && (work->hipDropFunc == NULL || work->hipDropFunc(obj) != 1)) {
        work->speed = D_800EB770_minigame;
        work->velY = -D_800EB744_minigame * 0.1f;
        if (work->flags & 0x10) {
            MgPlayerThrow(obj, D_800EB76C_minigame * 0.6f);
        }
        MgPlayerSePlay(work, 10);
    }
}

// Landing from a ground pound: a small bounce, two effects and rumble.
void MgPlayerStomped(omObjData *obj, MinigameActionWork *work, s32 floor, f32 x, f32 y, f32 z) {
    if (work->stompedFunc == NULL || work->stompedFunc(obj, floor) != 1) {
        work->velY = -D_800EB744_minigame * 0.6f;
        MgPlayerEffectPlay(obj, 7, x, y, z, 0, 0);
        MgPlayerEffectPlay(obj, 8, x, y, z, 0, 0);
        work->flags |= 0x80;
        MgPlayerSePlay(work, 11);
        omVibrate(work->player, 10, 0, 10);
    }
}

// Landing motion.
void MgPlayerLand(omObjData *obj, MinigameActorWork *work, s32 floor, f32 x, f32 y, f32 z) {
    if (work->landFunc == NULL || work->landFunc(obj, floor) != 1) {
        MgPlayerMotionSet(obj, 0x12);
        MgPlayerEffectPlay(obj, 8, x, y, z, 0, 0);
        work->flags &= ~0x80;
    }
}

// B button in the air: the jumping attack (motion 7), or a throw when holding.
void MgPlayerAirAttack(omObjData *obj, MinigameActionWork *work) {
    if (work->airAttackFunc == NULL || ((s32(*)(omObjData *))work->airAttackFunc)(obj) != 1) {
        if (work->flags & 0x10) {
            if (MgPlayerMotionSet(obj, 20) == 1) {
                work->velY = -D_800EB744_minigame * 0.4f;
                MgPlayerGrabEnd(obj);
                MgPlayerSePlay(work, 12);
            }
        } else if (MgPlayerMotionSet(obj, 7) == 1) {
            work->velY = -D_800EB744_minigame * 0.4f;
            MgPlayerSePlay(work, 6);
        }
    }
}

// Punch hit check, unless the minigame replaces it.
void MgPlayerPunchHitCall(omObjData *obj, f32 x, f32 y, f32 z) {
    MinigameCbWork *work = obj->data;

    if (work->punchHitFunc == NULL || work->punchHitFunc() != 1) {
        MgPlayerPunchHitCheck(obj, x, y, z);
    }
}

// The punch on the ground (motion 5), or a throw when holding.
void MgPlayerPunch(omObjData *obj, MinigameActionWork *work) {
    if (work->punchFunc == NULL || work->punchFunc() != 1) {
        if (work->flags & 0x10) {
            if (MgPlayerMotionSet(obj, 20) == 1) {
                MgPlayerGrabEnd(obj);
                MgPlayerSePlay(work, 12);
            }
        } else if (MgPlayerMotionSet(obj, 5) == 1) {
            MgPlayerSePlay(work, 5);
        }
    }
}

// During the throwing motion (flags 0x80) lets go of what is held, during the punch checks for hits.
void MgPlayerActionUpdateCall(omObjData *obj, s32 flags, f32 x, f32 y, f32 z) {
    MinigameCb128Work *work = obj->data;

    if (work->actionFunc == NULL || work->actionFunc() != 1) {
        if (flags & 0x80) {
            MgPlayerHitDownUpdate(obj);
        } else {
            MgPlayerPunchHitCheck(obj, x, y, z);
        }
    }
}

// Swinging the item down (motion 35): from frames 30 to 50, squashes players in front.
void MgPlayerSwingDownUpdate(omObjData *obj, f32 x, f32 y, f32 z) {
    MinigameActionWork *work = obj->data;
    MinigameActionWork *otherWork;
    omObjData *other;
    f32 frame;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 i;

    if (work->swingDownFunc == NULL || work->swingDownFunc(obj, &x, &y, &z) != 1) {
        HmfModelData[obj->model[0]].unk06 = 0xFF;
        frame = Hu3DMotionShiftTimeGet(obj->model[0]);
        if (frame == -1.0f) {
            frame = HmfModelData[obj->model[0]].unk40;
        }
        if (frame >= 30.0f && frame <= 50.0f) {
            x += sindf(work->angle) * (work->reach + work->radius);
            z += cosdf(work->angle) * (work->reach + work->radius);
            for (i = 0; i < D_800EC280_minigame; i++) {
                other = D_800EC598_minigame[i];
                otherWork = other->data;
                if (work != otherWork) {
                    dx = other->trans.x - x;
                    dy = other->trans.y - y;
                    dz = other->trans.z - z;
                    if (HuSqrtf(dx * dx + dy * dy + dz * dz) < otherWork->radius + work->hitRadius) {
                        MgPlayerSquashStart(other, 1);
                        MgPlayerMotionSet(other, 0);
                        MgPlayerEffectPlay(obj, 7, x, y, z, 0.0f, 0.0f);
                    }
                }
            }
        }
    }
}

// Swinging the item round (motion 36): from frames 10 to 25 it sweeps from one side to the other
// and leaves players it reaches dizzy.
void MgPlayerSwingRoundUpdate(omObjData *obj, f32 x, f32 y, f32 z) {
    MinigameActionWork *work = obj->data;
    MinigameActionWork *otherWork;
    omObjData *other;
    f32 frame;
    f32 angle;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 i;

    if (work->swingRoundFunc == NULL || work->swingRoundFunc(obj, &x, &y, &z) != 1) {
        HmfModelData[obj->model[0]].unk06 = 0xFF;
        frame = Hu3DMotionShiftTimeGet(obj->model[0]);
        if (frame == -1.0f) {
            frame = HmfModelData[obj->model[0]].unk40;
        }
        if (frame >= 10.0f && frame <= 25.0f) {
            angle = work->angle - 90.0f + (frame - 10.0f) * 12.0f;
            x += sindf(angle) * (work->reach + work->radius);
            z += cosdf(angle) * (work->reach + work->radius);
            for (i = 0; i < D_800EC280_minigame; i++) {
                other = D_800EC598_minigame[i];
                otherWork = other->data;
                if (work != otherWork) {
                    dx = other->trans.x - x;
                    dy = other->trans.y - y;
                    dz = other->trans.z - z;
                    if (HuSqrtf(dx * dx + dy * dy + dz * dz) < otherWork->radius + work->hitRadius) {
                        MgPlayerMotionSet(other, 0x25);
                        otherWork->speed = D_800EB760_minigame * 2.0f;
                        otherWork->angle = HuAngleWrap(atan2df(dx, dz) + 90.0f);
                        otherWork->dizzyTimer = 90;
                    }
                }
            }
        }
    }
}

// Whether obj's punch may hit; the minigame's function can say no.
s32 MgPlayerCanHitCheck(omObjData *obj) {
    MinigameE4510Work *work = obj->data;

    if (work->canHitFunc != NULL && work->canHitFunc() == 1) {
        return 0;
    }
    return 1;
}

// What happens when one player's attack touches another.
void MgPlayerHit(omObjData *obj, omObjData *other, f32 dx, f32 dz, u16 otherNo) {
    MinigameActionWork *work = obj->data;
    MinigameActionWork *otherWork = other->data;
    f32 dot;

    if (work->hitFunc == NULL || work->hitFunc(obj, other, dx, dz) != 1) {
        if (!(otherWork->flags & 0x200)) {
            dot = sindf(otherWork->angle);
            dot = MgDirDot(dot, cosdf(otherWork->angle), dx, dz);
            if (otherWork->flags & 0x10) {
                MgPlayerThrow(other, D_800EB768_minigame);
            }
            if (dot < 0.0f) {
                MgPlayerMotionSet(other, 0x1E);
                if (otherWork->velY == 1000.0f) {
                    otherWork->speed = -D_800EB760_minigame;
                } else {
                    otherWork->speed = -D_800EB760_minigame;
                    otherWork->velY = -D_800EB744_minigame * 0.6f;
                }
                otherWork->angle = HuAngleWrap(work->angle + 180.0f);
            } else {
                MgPlayerMotionSet(other, 0x1F);
                if (otherWork->velY == 1000.0f) {
                    otherWork->speed = D_800EB760_minigame;
                } else {
                    otherWork->speed = D_800EB760_minigame;
                    otherWork->velY = -D_800EB744_minigame * 0.6f;
                }
                otherWork->angle = work->angle;
            }
            MgPlayerEffectPlay(obj, 6, other->trans.x, other->trans.y, other->trans.z, 0.0f, atan2df(dx, dz) + 180.0f);
            MgPlayerSePlay(work, 8);
            omVibrate(work->player, 2, 3, 10);
            omVibrate(otherWork->player, 20, 0, 20);
        }
        work->touching = otherNo;
        otherWork->hitByPlayer = work->player;
    }
}

// Something is overhead at y: on the ground the player is squashed to fit under it, in the air they
// start to fall.
void MgPlayerFallStart(omObjData *obj, f32 y) {
    MinigameActionWork *work = obj->data;

    if (work->ceilingFunc == NULL || work->ceilingFunc(obj, &y) != 1) {
        if (work->velY == 1000.0f) {
            work->squeezeScale = (work->ceilingY - y) / work->height;
        } else if (work->velY < 0.0f) {
            work->velY = D_800EB744_minigame * 0.1f;
        }
    }
}

// Places and scales the player's shadow.
void MgPlayerShadowUpdate(omObjData *obj, f32 x, f32 y, f32 z, f32 floorY, Vec *normal) {
    MinigameActionWork *work = obj->data;
    f32 scale;

    if (work->shadowFunc == NULL || work->shadowFunc(obj, &x, &y, &z, &floorY, normal) != 1) {
        if (floorY != -65536.0f) {
            if (y != floorY) {
                if (D_800EB739_minigame == 1) {
                    floorY += 2.0f;
                }
                Hu3DModelPosSet(obj->model[1], x, floorY, z);
                floorY = y - floorY;
                if (floorY > 200.0f) {
                    scale = 0.6f;
                } else {
                    scale = 1.0 - fabs(floorY) / 500.0;
                }
                Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
            } else {
                if (D_800EB739_minigame == 1) {
                    floorY += 2.0f;
                }
                Hu3DModelPosSet(obj->model[1], x, floorY, z);
            }
            MgShadowConform(obj->model[1], normal);
            Hu3DModelAttrChange(obj->model[1], 4, 0);
        } else {
            Hu3DModelAttrChange(obj->model[1], 4, 4);
        }
    }
}
