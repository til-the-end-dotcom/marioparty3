#include "common.h"

// Shared minigame code: player actions (jump, attack, land, get hit). Each one first calls an optional
// per-minigame callback; a callback that returns 1 replaces the default behaviour.

typedef struct MinigameE4510Work {
    /* 0x000 */ char unk000[0x144];
    /* 0x144 */ s32 (*callback)(void);
} MinigameE4510Work;

typedef struct MinigameCbWork {
    /* 0x000 */ char unk000[0x140];
    /* 0x140 */ s32 (*callback)(void);
} MinigameCbWork;
void MgPlayerPunchHitCheck(omObjData *, f32, f32, f32);

typedef struct MinigameCb128Work {
    /* 0x000 */ char unk000[0x128];
    /* 0x128 */ s32 (*callback)(void);
} MinigameCb128Work;
void MgPlayerHitDownUpdate(omObjData *);

typedef struct MinigameActorWork {
    /* 0x000 */ char unk000[0x50];
    /* 0x050 */ u16 flags;
    /* 0x052 */ char unk052[0xCE];
    /* 0x120 */ s32 (*callback)(omObjData *, s32);
} MinigameActorWork;
void MgPlayerEffectPlay(omObjData *, u8, f32, f32, f32, f32, f32);

typedef struct MinigameCbPairWork {
    /* 0x000 */ char unk000[0x34];
    /* 0x034 */ f32 unk34;
    /* 0x038 */ f32 unk38;
    /* 0x03C */ f32 angle;
    /* 0x040 */ f32 unk40;
    /* 0x044 */ char unk044[4];
    /* 0x048 */ f32 radius;
    /* 0x04C */ char unk04C[4];
    /* 0x050 */ u16 flags;
    /* 0x052 */ char unk052[2];
    /* 0x054 */ s8 unk54;
    /* 0x055 */ char unk055[4];
    /* 0x059 */ s8 player;
    /* 0x05A */ char unk05A[0x12];
    /* 0x06C */ f32 reach;
    /* 0x070 */ f32 hitRadius;
    /* 0x074 */ char unk074[0x18];
    /* 0x08C */ f32 unk8C;
    /* 0x090 */ char unk090[0x20];
    /* 0x0B0 */ f32 unkB0;
    /* 0x0B4 */ char unk0B4[0xC];
    /* 0x0C0 */ s16 unkC0;
    /* 0x0C2 */ char unk0C2;
    /* 0x0C3 */ s8 unkC3;
    /* 0x0C4 */ char unk0C4[0x48];
    /* 0x10C */ s32 (*callback10C)(void);
    /* 0x110 */ s32 (*callback110)(omObjData *, s32);
    /* 0x114 */ s32 (*callback114)(omObjData *, f32 *);
    /* 0x118 */ s32 (*callback118)(omObjData *);
    /* 0x11C */ s32 (*callback11C)(omObjData *, s32);
    /* 0x120 */ char unk120[4];
    /* 0x124 */ s32 (*callback124)(void);
    /* 0x128 */ char unk128[4];
    /* 0x12C */ s32 (*callbackA)(omObjData *);
    /* 0x130 */ s32 (*callbackB)(omObjData *);
    /* 0x134 */ s32 (*callback134)(omObjData *, f32 *, f32 *, f32 *);
    /* 0x138 */ s32 (*callback138)(omObjData *, f32 *, f32 *, f32 *);
    /* 0x13C */ s32 (*callback13C)(void);
    /* 0x140 */ char unk140[8];
    /* 0x148 */ s32 (*callback148)(omObjData *, omObjData *, f32, f32);
    /* 0x14C */ s32 (*callback14C)(omObjData *, f32 *, f32 *, f32 *, f32 *, Vec *);
} MinigameCbPairWork;
void MgPlayerJump(omObjData *, MinigameCbPairWork *);
void MgPlayerAirAttack(omObjData *, MinigameCbPairWork *);
void MgPlayerSePlay(MinigameCbPairWork *, s32);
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

// A button: callback while holding, otherwise jump.
void MgPlayerButtonA(omObjData *obj, MinigameCbPairWork *work) {
    if (work->flags & 0x40) {
        if (work->unk38 == 1000.0f && (work->callbackA == NULL || work->callbackA(obj) != 1)) {
            MgPlayerMotionSet(obj, 0x23);
        }
    } else {
        MgPlayerJump(obj, work);
    }
}

// B button: callback while holding, otherwise attack.
void MgPlayerButtonB(omObjData *obj, MinigameCbPairWork *work) {
    if (work->flags & 0x40) {
        if (work->unk38 == 1000.0f && (work->callbackB == NULL || work->callbackB(obj) != 1)) {
            MgPlayerMotionSet(obj, 0x24);
        }
    } else {
        MgPlayerAirAttack(obj, work);
    }
}

// Starts a jump.
void MgPlayerJump(omObjData *obj, MinigameCbPairWork *work) {
    if (work->callback10C == NULL || work->callback10C() != 1) {
        if (work->unkB0 == 1.0f && MgPlayerMotionSet(obj, 6) == 1) {
            work->unk38 = -D_800EB744_minigame;
            work->flags &= ~0x80;
            MgPlayerSePlay(work, 3);
        }
    }
}

extern f32 D_800EB764_minigame;
void MgStickSmoothReset(omObjData *obj);

// Starts idle or walking from the stick.
void MgPlayerStickAction(omObjData *obj, MinigameCbPairWork *work, s32 arg2, s16 dx, s16 dy) {
    if (work->callback110 != NULL && work->callback110(obj, arg2) == 1) {
        return;
    }
    if (abs(dx) < 8 && abs(dy) < 8) {
        work->unk40 = D_800EB770_minigame;
        MgPlayerMotionSet(obj, 0x15);
        MgPlayerSePlay(work, 4);
        MgStickSmoothReset(obj);
    } else {
        MgPlayerMotionSet(obj, 1);
        work->unk40 = D_800EB764_minigame;
        MgPlayerSePlay(work, 1);
    }
}

// Z button action (motion 8), lets go of a held player (best guess).
void MgPlayerHipDrop(omObjData *obj, MinigameCbPairWork *work) {
    s32 r = MgPlayerMotionSet(obj, 8);

    if (r == 1 && (work->callback118 == NULL || work->callback118(obj) != 1)) {
        work->unk40 = D_800EB770_minigame;
        work->unk38 = -D_800EB744_minigame * 0.1f;
        if (work->flags & 0x10) {
            MgPlayerThrow(obj, D_800EB76C_minigame * 0.6f);
        }
        MgPlayerSePlay(work, 10);
    }
}

// Reaction with rumble, when hit from above (best guess).
void MgPlayerStomped(omObjData *obj, MinigameCbPairWork *work, s32 arg2, f32 x, f32 y, f32 z) {
    if (work->callback11C == NULL || work->callback11C(obj, arg2) != 1) {
        work->unk38 = -D_800EB744_minigame * 0.6f;
        MgPlayerEffectPlay(obj, 7, x, y, z, 0, 0);
        MgPlayerEffectPlay(obj, 8, x, y, z, 0, 0);
        work->flags |= 0x80;
        MgPlayerSePlay(work, 11);
        omVibrate(work->player, 10, 0, 10);
    }
}

// Landing motion.
void MgPlayerLand(omObjData *obj, MinigameActorWork *work, s32 arg2, f32 x, f32 y, f32 z) {
    if (work->callback == NULL || work->callback(obj, arg2) != 1) {
        MgPlayerMotionSet(obj, 0x12);
        MgPlayerEffectPlay(obj, 8, x, y, z, 0, 0);
        work->flags &= ~0x80;
    }
}

// Punch, or throw when holding someone.
void MgPlayerPunch(omObjData *obj, MinigameCbPairWork *work) {
    if (work->callback13C == NULL || ((s32(*)(omObjData *))work->callback13C)(obj) != 1) {
        if (work->flags & 0x10) {
            if (MgPlayerMotionSet(obj, 20) == 1) {
                work->unk38 = -D_800EB744_minigame * 0.4f;
                MgPlayerGrabEnd(obj);
                MgPlayerSePlay(work, 12);
            }
        } else if (MgPlayerMotionSet(obj, 7) == 1) {
            work->unk38 = -D_800EB744_minigame * 0.4f;
            MgPlayerSePlay(work, 6);
        }
    }
}

// Callback, else MgPlayerPunchHitCheck.
void MgPlayerPunchHitCall(omObjData *obj, f32 x, f32 y, f32 z) {
    MinigameCbWork *work = obj->data;

    if (work->callback == NULL || work->callback() != 1) {
        MgPlayerPunchHitCheck(obj, x, y, z);
    }
}

// Attack in the air, or throw when holding (best guess).
void MgPlayerAirAttack(omObjData *obj, MinigameCbPairWork *work) {
    if (work->callback124 == NULL || work->callback124() != 1) {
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

// Callback, else the hit-down or end update (best guess).
void MgPlayerDownUpdateCall(omObjData *obj, s32 flags, f32 x, f32 y, f32 z) {
    MinigameCb128Work *work = obj->data;

    if (work->callback == NULL || work->callback() != 1) {
        if (flags & 0x80) {
            MgPlayerHitDownUpdate(obj);
        } else {
            MgPlayerPunchHitCheck(obj, x, y, z);
        }
    }
}

// Keeps a held player with the holder (best guess).
void MgPlayerHoldUpdate(omObjData *obj, f32 x, f32 y, f32 z) {
    MinigameCbPairWork *work = obj->data;
    MinigameCbPairWork *otherWork;
    omObjData *other;
    f32 frame;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 i;

    if (work->callback134 == NULL || work->callback134(obj, &x, &y, &z) != 1) {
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

// Updates a player who is being held (best guess).
void MgPlayerHeldUpdate(omObjData *obj, f32 x, f32 y, f32 z) {
    MinigameCbPairWork *work = obj->data;
    MinigameCbPairWork *otherWork;
    omObjData *other;
    f32 frame;
    f32 angle;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 i;

    if (work->callback138 == NULL || work->callback138(obj, &x, &y, &z) != 1) {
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
                        otherWork->unk40 = D_800EB760_minigame * 2.0f;
                        otherWork->angle = HuAngleWrap(atan2df(dx, dz) + 90.0f);
                        otherWork->unkC0 = 90;
                    }
                }
            }
        }
    }
}

// False only when the callback returns 1 (best guess).
s32 MgPlayerCallbackCheck(omObjData *obj) {
    MinigameE4510Work *work = obj->data;

    if (work->callback != NULL && work->callback() == 1) {
        return 0;
    }
    return 1;
}

// What happens when one player's attack touches another.
void MgPlayerHit(omObjData *obj, omObjData *other, f32 dx, f32 dz, u16 arg4) {
    MinigameCbPairWork *work = obj->data;
    MinigameCbPairWork *otherWork = other->data;
    f32 dot;

    if (work->callback148 == NULL || work->callback148(obj, other, dx, dz) != 1) {
        if (!(otherWork->flags & 0x200)) {
            dot = sindf(otherWork->angle);
            dot = MgDirDot(dot, cosdf(otherWork->angle), dx, dz);
            if (otherWork->flags & 0x10) {
                MgPlayerThrow(other, D_800EB768_minigame);
            }
            if (dot < 0.0f) {
                MgPlayerMotionSet(other, 0x1E);
                if (otherWork->unk38 == 1000.0f) {
                    otherWork->unk40 = -D_800EB760_minigame;
                } else {
                    otherWork->unk40 = -D_800EB760_minigame;
                    otherWork->unk38 = -D_800EB744_minigame * 0.6f;
                }
                otherWork->angle = HuAngleWrap(work->angle + 180.0f);
            } else {
                MgPlayerMotionSet(other, 0x1F);
                if (otherWork->unk38 == 1000.0f) {
                    otherWork->unk40 = D_800EB760_minigame;
                } else {
                    otherWork->unk40 = D_800EB760_minigame;
                    otherWork->unk38 = -D_800EB744_minigame * 0.6f;
                }
                otherWork->angle = work->angle;
            }
            MgPlayerEffectPlay(obj, 6, other->trans.x, other->trans.y, other->trans.z, 0.0f, atan2df(dx, dz) + 180.0f);
            MgPlayerSePlay(work, 8);
            omVibrate(work->player, 2, 3, 10);
            omVibrate(otherWork->player, 20, 0, 20);
        }
        work->unk54 = arg4;
        otherWork->unkC3 = work->player;
    }
}

// Starts falling or bouncing from a height.
void MgPlayerFallStart(omObjData *obj, f32 y) {
    MinigameCbPairWork *work = obj->data;

    if (work->callback114 == NULL || work->callback114(obj, &y) != 1) {
        if (work->unk38 == 1000.0f) {
            work->unkB0 = (work->unk8C - y) / work->unk34;
        } else if (work->unk38 < 0.0f) {
            work->unk38 = D_800EB744_minigame * 0.1f;
        }
    }
}

// Places and scales the player's shadow.
void MgPlayerShadowUpdate(omObjData *obj, f32 x, f32 y, f32 z, f32 floorY, Vec *normal) {
    MinigameCbPairWork *work = obj->data;
    f32 scale;

    if (work->callback14C == NULL || work->callback14C(obj, &x, &y, &z, &floorY, normal) != 1) {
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
