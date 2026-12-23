#include "common.h"
#include "stackedDeck.h"

void stackedDeck_InitPlayer(omObjData *);
extern omObjData *D_800EC598_minigame[];

void MgFlowInit(void *);
void stackedDeck_InitGame(omObjData *obj);
void stackedDeck_InitViews(void);
extern s16 D_800EC1B8_minigame;
extern s16 D_800EC280_minigame;
extern s32 stackedDeck_FlowData;
extern const s16 stackedDeck_PreloadChars[];

extern omObjData *D_800EC1C0_minigame[];
extern u16 D_800EBE28_minigame;
extern f32 D_800EB73C_minigame;
void MgFloorTiltScaleSet(omObjData *, f32);
void MgFloorSlowdownSet(omObjData *, f32);
void MgFloorGripSet(omObjData *, f32);
void MgObjBoxSet(omObjData *, f32, f32, f32, f32, f32);
typedef struct StackedDeckInitWork {
    /* 0x00 */ u8 unk00[3];
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 unk05[0xB4 - 5];
} StackedDeckInitWork;

typedef struct StackedDeckPlayerData {
    /* 0x00 */ char unk00[0x3C];
    /* 0x3C */ f32 facing;
    /* 0x40 */ s32 speed;
    /* 0x44 */ char unk44[0xC];
    /* 0x50 */ u16 unk50;
    /* 0x52 */ char unk52[0x9A];
    /* 0xEC */ s32 unkEC;
} StackedDeckPlayerData;

extern f32 D_800EB744_minigame;
extern s32 stackedDeck_charVoiceBanks[];
extern s16 stackedDeck_launchSfxPlayed;
extern s16 stackedDeck_phaseTimer;
extern s16 stackedDeck_lastHitStarted;
extern s16 stackedDeck_hitEffectState;
extern s16 stackedDeck_pickerWaitFrames;
extern s16 stackedDeck_lineSpotTaken[];
extern s16 stackedDeck_pickerJumped;
extern s16 stackedDeck_lastInLine;
void stackedDeck_UpdateComStick(omObjData *obj);
void stackedDeck_CheckCardPound(omObjData *obj);
s32 MgPlayerMotionSet(omObjData *, u16);
void MgPlayerMain(omObjData *);

typedef struct StackedDeckPos {
    f32 x;
    f32 z;
} StackedDeckPos;

extern StackedDeckPos stackedDeck_cardSpots[];
extern s16 stackedDeck_flippedType;
extern s16 stackedDeck_topCardMoved;
extern s16 stackedDeck_bowserCardCount;
extern s16 stackedDeck_booCardCount;
extern s16 stackedDeck_cardSfxState;
extern s16 stackedDeck_spotTaken[];
extern s16 stackedDeck_topCard;
extern s16 stackedDeck_dealtCount;
extern u8 stackedDeck_finishedPhase;
extern s16 stackedDeck_toadCardCount;
void GMesTimerValueSet(s16);
void GMesTimerEnd(void);
extern s16 stackedDeck_shuffleCount;

void stackedDeck_SetCardFace(omObjData *obj, u8 anim);

typedef struct StackedDeckPlayer {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 pounded;
    /* 0x06 */ s16 motion;
    /* 0x08 */ s16 step;
    /* 0x0A */ u8 pad0A[0x6];
    /* 0x10 */ s16 flyDir;
    /* 0x12 */ s16 place;
    /* 0x14 */ s16 target;
    /* 0x16 */ s16 hasTarget;
    /* 0x18 */ f32 panicStickX;
    /* 0x1C */ f32 panicStickY;
    /* 0x20 */ f32 launchSpeed;
    /* 0x24 */ f32 launchHeight;
    /* 0x28 */ u8 pad28[0x5C];
} StackedDeckPlayer; // sizeof 0x84

typedef struct StackedDeckCard {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 flipped;
    /* 0x06 */ s16 inPlay;
    /* 0x08 */ s16 faceUp;
    /* 0x0A */ s16 spot;
    /* 0x0C */ s16 cardStep;
    /* 0x0E */ s16 shadowAlpha;
    /* 0x10 */ s16 backAlpha;
    /* 0x12 */ s16 landedFrames;
    /* 0x14 */ u8 pad14[0x4];
    /* 0x18 */ f32 velY;
    /* 0x1C */ f32 flipAngle;
    /* 0x20 */ f32 scale;
    /* 0x24 */ f32 shadowScaleX;
    /* 0x28 */ f32 shadowScaleZ;
    /* 0x2C */ f32 shadowOfsX;
    /* 0x30 */ f32 shadowOfsZ;
    /* 0x34 */ u8 pad34[0x50];
} StackedDeckCard; // sizeof 0x84

// Toad, Boo and Baby Bowser.
typedef struct StackedDeckCharacter {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 charState;
    /* 0x06 */ s16 charMotion;
    /* 0x08 */ s16 charTimer;
    /* 0x0A */ s16 exitDir;
    /* 0x0C */ s16 alpha;
    /* 0x0E */ s16 sfxTimer;
    /* 0x10 */ u8 pad10[0x8];
    /* 0x18 */ f32 velY;
    /* 0x1C */ f32 angle;
    /* 0x20 */ f32 velX;
    /* 0x24 */ f32 velZ;
    /* 0x28 */ f32 shadowScale;
    /* 0x2C */ f32 charScale;
    /* 0x30 */ u8 pad30[0x54];
} StackedDeckCharacter; // sizeof 0x84

extern StackedDeckPlayer stackedDeck_players[];
extern StackedDeckCard stackedDeck_cards[];
extern StackedDeckCharacter stackedDeck_characters[];
extern s16 stackedDeck_poofState;

void stackedDeck_CalcStepToward(f32, f32, f32, f32, f32 *, f32 *, f32);

extern u8 stackedDeck_phase;

void stackedDeck_InitEnvironment(void);

extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];

void stackedDeck_WaitExitWipeOut(omObjData *obj);

void stackedDeck_ExitOverlay(omObjData *obj);

typedef struct StackedDeckWork {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 swingDir;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ f32 angle;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ s16 unk_42;
    /* 0x44 */ Vec unk_44;
    /* 0x50 */ Vec unk_50;
    /* 0x5C */ Vec unk_5C;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ Vec unk_78;
} StackedDeckWork; // sizeof 0x84
extern StackedDeckWork stackedDeck_work[50];

void stackedDeck_InitPoofEffect(omObjData *);

void stackedDeck_InitHitEffect(omObjData *);

void stackedDeck_InitStageArea(omObjData *);

void stackedDeck_InitBackground(omObjData *);

extern s16 stackedDeck_backgroundSpriteId;
extern u16 stackedDeck_backgroundSprite;
extern f32 stackedDeck_backgroundX;
extern f32 stackedDeck_backgroundY;
void espAttrSet(u16, s32);

extern u8 stackedDeck_pickerAirborne;
extern s8 stackedDeck_rankCounts[4];
extern s16 stackedDeck_coinRanks[4];
extern s16 stackedDeck_turnRanks[4];
extern s8 stackedDeck_rankPlayers[4][4];
void MgFlowStateSet(s32);
void stackedDeck_UpdateGame(omObjData *);

// Entry point of the overlay.
void stackedDeck_OverlayMain(void) {
    stackedDeck_InitEnvironment();
}

// Add to an angle and wrap it to 0 up to 360.
f32 stackedDeck_AddAngle(f32 angle, f32 delta) {
    angle += delta;
    while (angle >= 360.0f) {
        angle -= 360.0f;
    }
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Random number from 0 to n - 1.
s32 stackedDeck_Rand(s32 n) {
    return ((u32)((rand8() & 0xFF) * n) >> 8) & 0xFF;
}

// Clear the work array.
void stackedDeck_InitWork(void) {
    StackedDeckWork *work;
    u32 i;

    for (i = 0, work = stackedDeck_work; i < 50; i++, work++) {
        work->obj = NULL;
        work->swingDir = 0;
        work->unk_06 = 0;
        work->unk_08 = 0;
        work->unk_0A = 0;
        work->unk_0C = 0;
        work->unk_0E = 0;
        work->unk_10 = 0;
        work->unk_12 = 0;
        work->unk_14 = 0;
        work->unk_16 = 0;
        work->angle = 0;
        work->unk_1C = 0;
        work->unk_20 = 0;
        work->unk_24 = 0;
        work->unk_28 = 0;
        work->unk_2C = 0;
        work->unk_30 = 0;
        work->unk_34 = 0;
        work->unk_38 = 0;
        work->unk_3C = 0;
        work->unk_40 = -1;
        work->unk_42 = -1;
        work->unk_44.x = work->unk_44.y = work->unk_44.z = 0.0f;
        work->unk_50.x = work->unk_50.y = work->unk_50.z = 0.0f;
        work->unk_5C.x = work->unk_5C.y = work->unk_5C.z = 0.0f;
        work->unk_68 = 0.0f;
        work->unk_6C = 0.0f;
        work->unk_70 = 0.0f;
        work->unk_74 = 0.0f;
        work->unk_78.x = work->unk_78.y = work->unk_78.z = 0.0f;
    }
}

// Clear a player's controller input for this frame.
void stackedDeck_ClearPadInput(s32 player) {
    D_800CDA7C_main[GwPlayer[player].pad] = 0;
    D_800D5558_main[GwPlayer[player].pad] = 0;
    D_800CBB6E_main[GwPlayer[player].pad] = 0;
    D_800D20A1_main[GwPlayer[player].pad] = 0;
}

// Debug: print a zoom and rotation worked out from two points. Nothing in this overlay calls it.
void stackedDeck_DebugPrintViewForPoints(f32 x0, f32 z0, f32 x1, f32 z1) {
    f32 dx;
    f32 dz;
    f32 zoom;
    f32 rot;

    dx = __builtin_fabs(x0 - x1) * 5.0;
    dz = __builtin_fabs(z0 - z1) * 5.0;
    zoom = sqrtf(dx * dx + dz * dz);
    rot = stackedDeck_AddAngle(atan2df(dx, dz), 0.0f);
    osSyncPrintf("Zoom = %f\n", zoom);
    osSyncPrintf("Rot  = %f\n", 360.0f - rot);
}

// Debug: move the camera with a controller and print it. Nothing in this overlay calls it.
void stackedDeck_DebugCameraControl(s32 conNo) {
    s16 no = conNo;
    s16 i;

    if ((u16)conNo >= 4) {
        osSyncPrintf("\n ConNo False! \n");
        return;
    }
    if (D_800CDA7C_main[no] & 0x400) {
        for (i = 0; i < 1; i++) {
            CRotM[i].x = stackedDeck_AddAngle(CRotM[i].x, 1.0f);
        }
    }
    if (D_800CDA7C_main[no] & 0x800) {
        for (i = 0; i < 1; i++) {
            CRotM[i].x = stackedDeck_AddAngle(CRotM[i].x, -1.0f);
        }
    }
    if (D_800CDA7C_main[no] & 0x200) {
        for (i = 0; i < 1; i++) {
            CRotM[i].y = stackedDeck_AddAngle(CRotM[i].y, 1.0f);
        }
    }
    if (D_800CDA7C_main[no] & 0x100) {
        for (i = 0; i < 1; i++) {
            CRotM[i].y = stackedDeck_AddAngle(CRotM[i].y, -1.0f);
        }
    }
    if ((u16)D_800CDA7C_main[no] & 0x8000) {
        for (i = 0; i < 1; i++) {
            CZoomM[i] += 10.0f;
        }
    }
    if (D_800CDA7C_main[no] & 0x4000) {
        for (i = 0; i < 1; i++) {
            CZoomM[i] -= 10.0f;
        }
    }
    if (D_800CDA7C_main[no] & 2) {
        for (i = 0; i < 1; i++) {
            CenterM[i].x -= 10.0f;
        }
    }
    if (D_800CDA7C_main[no] & 1) {
        for (i = 0; i < 1; i++) {
            CenterM[i].x += 10.0f;
        }
    }
    if (D_800CDA7C_main[no] & 8) {
        for (i = 0; i < 1; i++) {
            CenterM[i].y += 10.0f;
        }
    }
    if (D_800CDA7C_main[no] & 4) {
        for (i = 0; i < 1; i++) {
            CenterM[i].y -= 10.0f;
        }
    }
    if (D_800CDA7C_main[no] & 0x2000) {
        osSyncPrintf("\n");
        for (i = 0; i < 1; i++) {
            osSyncPrintf("CameraNo / %d   Zoom / %f\n", i, CZoomM[i]);
            osSyncPrintf("Rot:   X / %f   Y / %f   Z / %f\n", CRotM[i].x, CRotM[i].y, CRotM[i].z);
            osSyncPrintf("Center:   X / %f   Y / %f   Z / %f\n", CenterM[i].x, CenterM[i].y, CenterM[i].z);
        }
    }
}

// Change the game phase.
void stackedDeck_SetPhase(u8 phase) {
    stackedDeck_phase = phase;
}

// Blend a character into a motion, if it is not already playing it.
void stackedDeck_SetCharacterMotion(omObjData *obj, s16 motion, s16 start, s16 end, s16 attr, s16 *current) {
    if (*current != motion) {
        Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[motion]].unk02, start, end, attr);
        *current = motion;
    }
}

// Add the speed to a value, then reduce the speed by gravity.
f32 stackedDeck_ApplyVelocity(f32 value, f32 *speed, f32 gravity) {
    f32 v;

    v = *speed;
    *speed = v - gravity;
    return value + v;
}

extern s16 stackedDeck_cardFaceAnims[];
extern void *stackedDeck_faceAnimData[];
extern const char stackedDeck_cardFaceMaterial[];

// Change the picture on a card's face.
void stackedDeck_SetCardFace(omObjData *obj, u8 face) {
    HmfAnimKill(stackedDeck_cardFaceAnims[obj->work[0]]);
    stackedDeck_cardFaceAnims[obj->work[0]] = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, stackedDeck_faceAnimData[face], 0, stackedDeck_cardFaceMaterial);
}

// Stick-like X and Z steps of the given size from (x, z) toward a target.
void stackedDeck_CalcStepToward(f32 targetX, f32 targetZ, f32 x, f32 z, f32 *outX, f32 *outZ, f32 speed) {
    f32 dx = x - targetX;
    f32 dz = z - targetZ;
    f32 absX;
    f32 absZ;
    f32 n;
    f32 d;
    f32 m;

    // does nothing, but this test of both values is needed to match
    if (dx == 0.0f && dz == 0.0f) {
    }
    absX = fabsf(dx);
    absZ = fabsf(dz);
    if (absX >= absZ) {
        if (dx >= 0.0f) {
            *outX = -speed;
        } else {
            *outX = speed;
        }
        n = dz;
        d = speed;
        m = absX;
        if (d == 0.0f) {
            d = 1.0f;
        }
        d = m / d;
        if (d == 0.0f) {
            d = 1.0f;
        }
        *outZ = -(n / d);
    } else {
        if (dz >= 0.0f) {
            *outZ = -speed;
        } else {
            *outZ = speed;
        }
        n = dx;
        d = speed;
        m = absZ;
        if (d == 0.0f) {
            d = 1.0f;
        }
        d = m / d;
        if (d == 0.0f) {
            d = 1.0f;
        }
        *outX = -(n / d);
    }
}

// Does nothing.
void stackedDeck_UpdateStageArea(void) {
}

// Set the floor physics and the area that players can move in.
void stackedDeck_InitStageArea(omObjData *obj) {
    StackedDeckInitWork *work;

    D_800EC1C0_minigame[D_800EBE28_minigame++] = obj;
    work = HuMemAllocTag(sizeof(StackedDeckInitWork), 0x7918);
    obj->data = work;
    memset(work, 0, sizeof(StackedDeckInitWork));
    work->unk03 = 1;
    work->unk04 = 0;
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorGripSet(obj, D_800EB73C_minigame);
    MgObjBoxSet(D_800EC1C0_minigame[0], 1.0f, -5060.0f, -5000.0f, 5060.0f, 5000.0f);
    obj->func = (void (*)(omObjData *))stackedDeck_UpdateStageArea;
}

// Create the object that sets up the floor.
void stackedDeck_CreateStageArea(void) {
    omObjData *obj = omAddObj(998, 1, 1, -1, stackedDeck_InitStageArea);

    obj->work[0] = 0;
    stackedDeck_work[0].obj = obj;
}

// Does nothing.
void stackedDeck_UpdateBackground(void) {
}

// Show the background picture.
void stackedDeck_InitBackground(omObjData *obj) {
    stackedDeck_backgroundSpriteId = espFileLoad(0x4B0000);
    stackedDeck_backgroundSprite = InitEspriteSlot(stackedDeck_backgroundSpriteId, 0, 0);
    espAttrSet(stackedDeck_backgroundSprite, 0x4000);
    stackedDeck_backgroundX = 160.0f;
    stackedDeck_backgroundY = 120.0f;
    espPosSet(stackedDeck_backgroundSprite, 160, 120);
    obj->func = stackedDeck_UpdateBackground;
}

// Create the background object.
void stackedDeck_CreateBackground(void) {
    omObjData *obj = omAddObj(999, 1, 1, -1, stackedDeck_InitBackground);

    obj->work[0] = 0;
    stackedDeck_work[1].obj = obj;
}

// Does nothing. Nothing in this overlay calls it.
void stackedDeck_UnusedStubA(void) {
}

void stackedDeck_CalcStepToward(f32, f32, f32, f32, f32 *, f32 *, f32);

// Computer picker: walk to a random card that is still in play and ground pound it.
void stackedDeck_UpdateComStick(omObjData *obj) {
    StackedDeckPlayer *cpu = &stackedDeck_players[obj->work[0]];
    StackedDeckCard *cards;
    omObjData *cardObj;
    f32 stickX;
    f32 stickY;

    if (cpu->hasTarget == 0) {
        cpu->target = (u8)(rand8() % 12);
        cards = stackedDeck_cards;
        while (TRUE) {
            if (cards[cpu->target].inPlay == 1) {
                cpu->hasTarget = 1;
                return;
            }
            if (++cpu->target >= 12) {
                cpu->target = 0;
            }
        }
    }
    cardObj = stackedDeck_cards[cpu->target].obj;
    stackedDeck_CalcStepToward(cardObj->trans.x, cardObj->trans.z, obj->trans.x, obj->trans.z, &stickX, &stickY, 60.0f);
    D_800CBB6E_main[obj->work[3]] = stickX;
    D_800D20A1_main[obj->work[3]] = -stickY;
    if (cardObj->trans.x - 45.0f <= obj->trans.x && obj->trans.x <= cardObj->trans.x + 45.0f) {
        if (cardObj->trans.z - 67.5f <= obj->trans.z && obj->trans.z <= cardObj->trans.z + 67.5f) {
            D_800D5558_main[obj->work[3]] |= 0x8000;
            D_800D5558_main[obj->work[3]] |= 0x2000;
        }
    }
}

// Part of the player data. unk5C == 0x200 with unk50 == 0x80 is taken to be a ground pound.
typedef struct StackedDeckPlayerDataView {
    /* 0x00 */ char unk00[0x50];
    /* 0x50 */ u16 unk50;
    /* 0x52 */ char unk52[0xA];
    /* 0x5C */ u32 unk5C;
} StackedDeckPlayerDataView;
extern u8 stackedDeck_pickerAirborne;

// Flip the card the picker ground pounds, and keep the picker on the table.
void stackedDeck_CheckCardPound(omObjData *obj) {
    StackedDeckPlayer *picker = &stackedDeck_players[obj->work[0]];
    StackedDeckPlayerDataView *data = obj->data;
    StackedDeckCard *card;
    omObjData *cardObj;
    s16 i;

    if (picker->pounded == 0 && data->unk5C == 0x200 && data->unk50 == 0x80) {
        picker->pounded = 1;
        for (i = 0; i < 12; i++) {
            card = &stackedDeck_cards[i];
            cardObj = card->obj;
            if (cardObj->trans.x - 90.0f < obj->trans.x && obj->trans.x < cardObj->trans.x + 90.0f) {
                if (cardObj->trans.z - 135.0f < obj->trans.z && obj->trans.z < cardObj->trans.z + 135.0f) {
                    if (*(s32 *)&card->flipped == 1) { // flipped and inPlay are tested as one word
                        picker->target = 0;
                        picker->hasTarget = 0;
                        card->flipped = 1;
                        stackedDeck_flippedType = cardObj->work[1];
                        stackedDeck_finishedPhase = 6;
                    }
                }
            }
        }
    }
    if (data->unk5C != 0x200 && data->unk50 != 0x80 && obj->trans.y <= 1.0f) {
        picker->pounded = 0;
        stackedDeck_pickerAirborne = 0;
    }
    if (obj->trans.y > 1.0f) {
        stackedDeck_pickerAirborne = 1;
    }
    if (obj->trans.z > 800.0f) {
        obj->trans.z = 800.0f;
    }
    if (obj->trans.x < -500.0f) {
        obj->trans.x = -500.0f;
    }
    if (obj->trans.x > 500.0f) {
        obj->trans.x = 500.0f;
    }
}

const char stackedDeck_cardFaceMaterial[] = "card_k_DEF";

// Move and animate one player according to the game phase.
void stackedDeck_UpdatePlayer(omObjData *obj) {
    f32 stickX;
    f32 stickY;
    StackedDeckPlayer *slot;
    StackedDeckPlayer *other;
    StackedDeckCard *card;
    StackedDeckCharacter *character;
    StackedDeckPlayerData *data;
    omObjData *cardObj;
    omObjData *characterObj;
    omObjData *otherObj;
    s16 i;
    s16 j;
    s16 otherStep;
    f32 tx;
    s16 waiting;

    slot = &stackedDeck_players[obj->work[0]];
    data = obj->data;
    if (stackedDeck_phase != 6) {
        stackedDeck_ClearPadInput(obj->work[0]);
    }
    switch (stackedDeck_phase) {
        case 1:
        case 2:
        case 3:
            obj->rot.y = 0.0f;
            data->facing = 180.0f;
            break;
        case 4:
            if (obj->work[1] == 0) {
                if (obj->trans.x > 0.0f) {
                    D_800CBB6E_main[obj->work[3]] = -60;
                } else if (obj->trans.z > 800.0f) {
                    D_800D20A1_main[obj->work[3]] = 60;
                }
                if (obj->trans.z <= 800.0f) {
                    stackedDeck_finishedPhase = 4;
                }
            } else if (stackedDeck_lastInLine >= obj->work[1]) {
                if ((obj->work[1] - 1) * 140.0f < obj->trans.x) {
                    D_800CBB6E_main[obj->work[3]] = -60;
                } else {
                    obj->trans.x = (obj->work[1] - 1) * 140.0f;
                    data->facing = 180.0f;
                }
            }
            break;
        case 5:
            if (obj->work[1] != 0) {
                if (stackedDeck_lastInLine >= obj->work[1]) {
                    if ((obj->work[1] - 1) * 140.0f < obj->trans.x) {
                        D_800CBB6E_main[obj->work[3]] = -60;
                    } else {
                        obj->trans.x = (obj->work[1] - 1) * 140.0f;
                        data->facing = 180.0f;
                    }
                }
            }
            break;
        case 13:
            if (obj->work[1] == 0) {
                if (obj->trans.x > 0.0f) {
                    D_800CBB6E_main[obj->work[3]] = -60;
                } else if (obj->trans.z > 800.0f) {
                    D_800D20A1_main[obj->work[3]] = 60;
                }
                if (obj->trans.z <= 800.0f) {
                    stackedDeck_finishedPhase = 13;
                }
            } else if (stackedDeck_lastInLine >= obj->work[1]) {
                if ((obj->work[1] - 1) * 140.0f < obj->trans.x) {
                    D_800CBB6E_main[obj->work[3]] = -60;
                } else {
                    obj->trans.x = (obj->work[1] - 1) * 140.0f;
                    data->facing = 180.0f;
                }
            }
            break;
        case 6:
            if (stackedDeck_phaseTimer >= 286) {
                stackedDeck_ClearPadInput(obj->work[0]);
            } else {
                if (obj->work[1] == 0) {
                    if (GwPlayer[obj->work[0]].stat & 1) {
                        stackedDeck_ClearPadInput(obj->work[0]);
                        stackedDeck_UpdateComStick(obj);
                    }
                    stackedDeck_CheckCardPound(obj);
                    stackedDeck_pickerJumped = 0;
                } else if (stackedDeck_lastInLine >= obj->work[1]) {
                    stackedDeck_ClearPadInput(obj->work[0]);
                    if ((obj->work[1] - 1) * 140.0f < obj->trans.x) {
                        D_800CBB6E_main[obj->work[3]] = -60;
                    } else {
                        obj->trans.x = (obj->work[1] - 1) * 140.0f;
                        data->facing = 180.0f;
                    }
                }
                stackedDeck_pickerWaitFrames = 0;
            }
            break;
        case 7:
            if (obj->work[1] == 0) {
                for (i = 0; i < 12; i++) {
                    card = &stackedDeck_cards[i];
                    cardObj = card->obj;
                    if (card->flipped == 1) {
                        break;
                    }
                }
                if (data->unk50 == 0x80 || (cardObj->trans.x - 90.0f < obj->trans.x && obj->trans.x < cardObj->trans.x + 90.0f && cardObj->trans.z - 135.0f < obj->trans.z && obj->trans.z < cardObj->trans.z + 135.0f && card->flipped == 1 && stackedDeck_pickerJumped == 0)) {
                    MgPlayerMotionSet(obj, 0);
                    D_800D5558_main[obj->work[3]] |= 0x8000;
                    stackedDeck_pickerJumped = 1;
                }
            }
            if (obj->work[1] == 0) {
                if (stackedDeck_pickerWaitFrames == 3) {
                    stackedDeck_pickerWaitFrames = 4;
                    HuAudFXPlayPlayerChecked(0x445, obj->work[0]);
                    data->facing = 0.0f;
                } else {
                    if (stackedDeck_pickerWaitFrames < 3) {
                        stackedDeck_pickerWaitFrames++;
                    }
                    data->facing = 0.0f;
                }
                if (obj->trans.x >= -175.0f && obj->trans.x <= 175.0f) {
                    if (obj->trans.x < -20.0f) {
                        D_800CBB6E_main[obj->work[3]] = 60;
                    } else if (obj->trans.x > 20.0f) {
                        D_800CBB6E_main[obj->work[3]] = -60;
                    }
                }
                if (obj->trans.x < -175.0f) {
                    if (obj->trans.x < -370.0f) {
                        D_800CBB6E_main[obj->work[3]] = 60;
                    } else if (obj->trans.x > -330.0f) {
                        D_800CBB6E_main[obj->work[3]] = -60;
                    }
                }
                if (obj->trans.x > 175.0f) {
                    if (obj->trans.x < 330.0f) {
                        D_800CBB6E_main[obj->work[3]] = 60;
                    } else if (obj->trans.x > 370.0f) {
                        D_800CBB6E_main[obj->work[3]] = -60;
                    }
                }
            } else if (stackedDeck_lastInLine >= obj->work[1]) {
                if ((obj->work[1] - 1) * 140.0f < obj->trans.x) {
                    D_800CBB6E_main[obj->work[3]] = -60;
                } else {
                    obj->trans.x = (obj->work[1] - 1) * 140.0f;
                    data->facing = 180.0f;
                }
            }
            stackedDeck_launchSfxPlayed = 0;
            break;
        case 8:
            if (obj->work[1] == 0) {
                character = &stackedDeck_characters[0];
                switch (slot->step) {
                    case 0:
                        if (character->charState == 2 && slot->motion != 39) {
                            MgPlayerMotionSet(obj, 39);
                            slot->motion = 39;
                        }
                        if (slot->motion == 39) {
                            if (D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 <= HmfModelData[obj->model[0]].unk40) {
                                slot->step = 1;
                                slot->motion = 0;
                            }
                        }
                        break;
                    case 1:
                        if (stackedDeck_lastInLine >= 2) {
                            stackedDeck_CalcStepToward((stackedDeck_lastInLine - 1) * 140.0f, 800.0f, obj->trans.x, obj->trans.z, &stickX, &stickY, 60.0f);
                            D_800CBB6E_main[obj->work[3]] = stickX;
                            D_800D20A1_main[obj->work[3]] = -stickY;
                            if ((stackedDeck_lastInLine - 1) * 140.0f - 10.0f < obj->trans.x && obj->trans.x < (stackedDeck_lastInLine - 1) * 140.0f + 10.0f) {
                                slot->step = 2;
                                data->speed = 0;
                                obj->trans.x = (stackedDeck_lastInLine - 1) * 140.0f;
                            }
                        } else {
                            stackedDeck_CalcStepToward(stackedDeck_lastInLine * 140.0f, 800.0f, obj->trans.x, obj->trans.z, &stickX, &stickY, 60.0f);
                            D_800CBB6E_main[obj->work[3]] = stickX;
                            D_800D20A1_main[obj->work[3]] = -stickY;
                            if (stackedDeck_lastInLine * 140.0f - 10.0f < obj->trans.x && obj->trans.x < stackedDeck_lastInLine * 140.0f + 10.0f) {
                                slot->step = 2;
                                data->speed = 0;
                                obj->trans.x = stackedDeck_lastInLine * 140.0f;
                            }
                        }
                        break;
                    case 2:
                        if (obj->trans.z < 1100.0f) {
                            D_800D20A1_main[obj->work[3]] = -60;
                        } else {
                            obj->trans.z = 1100.0f;
                            if ((stackedDeck_lastInLine - 1) * 140.0f < obj->trans.x) {
                                D_800CBB6E_main[obj->work[3]] = -60;
                            } else {
                                data->speed = 0;
                                obj->trans.x = (stackedDeck_lastInLine - 1) * 140.0f;
                                if (data->facing <= 200.0f && data->facing >= 160.0f) {
                                    if (slot->motion != 0) {
                                        MgPlayerMotionSet(obj, 2);
                                        obj->motion[0] = obj->motion[43];
                                        MgPlayerMotionSet(obj, 0);
                                        slot->motion = 0;
                                    }
                                    data->facing = 180.0f;
                                    if (character->charState == 5) {
                                        slot->step = 0;
                                        stackedDeck_finishedPhase = 8;
                                        character->charState = 0;
                                    }
                                } else {
                                    data->facing = stackedDeck_AddAngle(data->facing, -15.0f);
                                    if (slot->motion != 2) {
                                        MgPlayerMotionSet(obj, 2);
                                        obj->motion[43] = obj->motion[0];
                                        obj->motion[0] = obj->motion[2];
                                        slot->motion = 2;
                                    }
                                }
                            }
                        }
                        break;
                }
            } else if (stackedDeck_lastInLine >= obj->work[1]) {
                for (i = 0; i < 4; i++) {
                    other = &stackedDeck_players[i];
                    otherObj = other->obj;
                    if (otherObj->work[1] == 0) {
                        break;
                    }
                }
                if (otherObj->trans.x > 60.0f) {
                    if (obj->work[1] == 1) {
                        if (obj->trans.z > 800.0f) {
                            D_800D20A1_main[obj->work[3]] = 60;
                        }
                    } else if ((obj->work[1] - 2) * 140.0f < obj->trans.x) {
                        D_800CBB6E_main[obj->work[3]] = -60;
                    } else {
                        obj->trans.x = (obj->work[1] - 2) * 140.0f;
                        data->facing = 180.0f;
                    }
                }
            }
            if (obj->work[0] == 3 && stackedDeck_finishedPhase == 8) {
                for (i = 0; i < 4; i++) {
                    other = &stackedDeck_players[i];
                    otherObj = other->obj;
                    if (otherObj->work[1] == 0) {
                        otherObj->work[1] = stackedDeck_lastInLine;
                    } else if (stackedDeck_lastInLine >= otherObj->work[1]) {
                        otherObj->work[1]--;
                    }
                }
            }
            break;
        case 9:
            character = &stackedDeck_characters[1];
            if (obj->work[1] == 0) {
                switch (slot->step) {
                    case 0:
                        data->facing = 0.0f;
                        if (character->charState == 2 && slot->motion != 40) {
                            MgPlayerMotionSet(obj, 40);
                            slot->motion = 40;
                        }
                        if (slot->motion == 40) {
                            if (D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 <= HmfModelData[obj->model[0]].unk40) {
                                slot->step = 1;
                                slot->motion = 0;
                                obj->motion[43] = obj->motion[2];
                                obj->motion[2] = obj->motion[42];
                                CharFXPlayPlayer(0x286, obj->work[0]);
                            }
                        }
                        break;
                    case 1:
                        if (obj->trans.z < 800.0f) {
                            stackedDeck_CalcStepToward(150.0f, 800.0f, obj->trans.x, obj->trans.z, &stickX, &stickY, 60.0f);
                        } else {
                            stackedDeck_CalcStepToward(150.0f, 1600.0f, obj->trans.x, obj->trans.z, &stickX, &stickY, 60.0f);
                        }
                        D_800CBB6E_main[obj->work[3]] = stickX;
                        D_800D20A1_main[obj->work[3]] = -stickY;
                        if (obj->trans.z > 1500.0f) {
                            obj->trans.z = 3000.0f;
                            obj->motion[2] = obj->motion[43];
                            slot->step = 2;
                        }
                        break;
                    case 2:
                        slot->step = 3;
                        break;
                }
            } else if (stackedDeck_lastInLine >= obj->work[1]) {
                switch (slot->step) {
                    case 0:
                        if (character->charState == 2 && slot->motion != 40) {
                            data->facing = 180.0f;
                            MgPlayerMotionSet(obj, 40);
                            slot->motion = 40;
                        }
                        if (slot->motion == 40) {
                            if (D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 <= HmfModelData[obj->model[0]].unk40) {
                                slot->step = 1;
                                slot->motion = 0;
                                obj->motion[43] = obj->motion[2];
                                obj->motion[2] = obj->motion[42];
                            }
                        }
                        break;
                    case 1:
                        for (i = 0; i < 4; i++) {
                            other = &stackedDeck_players[i];
                            otherObj = other->obj;
                            if (otherObj->work[1] == 0) {
                                break;
                            }
                        }
                        otherStep = other->step;
                        if (otherStep == 1 && otherObj->trans.z > 800.0f && otherObj->trans.x > -150.0f && otherObj->trans.x < 450.0f) {
                            j = (u8)(rand8() % 100);
                            switch (obj->work[1]) {
                                case 1:
                                    slot->panicStickX = -60.0f;
                                    slot->panicStickY = -j;
                                    break;
                                case 2:
                                    slot->panicStickX = !(rand8() & 1) ? j : -j;
                                    slot->panicStickY = -60.0f;
                                    break;
                                case 3:
                                    slot->panicStickX = 60.0f;
                                    slot->panicStickY = -j;
                                    break;
                            }
                            slot->step = 2;
                            CharFXPlayPlayer(0x286, obj->work[0]);
                        }
                        break;
                    case 2:
                        D_800CBB6E_main[obj->work[3]] = slot->panicStickX;
                        D_800D20A1_main[obj->work[3]] = slot->panicStickY;
                        if (obj->trans.z > 1500.0f || obj->trans.x < -1000.0f || obj->trans.x > 1000.0f) {
                            obj->trans.z = 3000.0f;
                            obj->motion[2] = obj->motion[43];
                            slot->step = 3;
                        }
                        break;
                }
            }
            waiting = 0;
            if (obj->work[0] == 3) {
                for (i = 0; i < 4; i++) {
                    other = &stackedDeck_players[i];
                    otherObj = other->obj;
                    if (other->step != 3) {
                        if (stackedDeck_lastInLine >= otherObj->work[1]) {
                            waiting = 1;
                        }
                    }
                }
                if (waiting == 0 && character->charState == 5) {
                    for (i = 0; i < 4; i++) {
                        other = &stackedDeck_players[i];
                        other->step = 0;
                    }
                    stackedDeck_finishedPhase = 9;
                    character->charState = 0;
                }
            }
            break;
        case 10:
            if (stackedDeck_lastInLine >= obj->work[1]) {
                switch (slot->step) {
                    case 0:
                        j = rand8() % (stackedDeck_lastInLine + 1);
                        while (TRUE) {
                            if (stackedDeck_lineSpotTaken[j] == 0) {
                                obj->work[1] = j;
                                obj->trans.x = j * 140.0f;
                                obj->trans.z = 1500.0f;
                                slot->step = 1;
                                data->speed = 0;
                                stackedDeck_lineSpotTaken[j] = 1;
                                break;
                            }
                            j++;
                            if (j > stackedDeck_lastInLine) {
                                j = 0;
                            }
                        }
                        break;
                    case 1:
                        if (obj->trans.z > 1100.0f) {
                            D_800D20A1_main[obj->work[3]] = 60;
                        } else {
                            data->speed = 0;
                            obj->trans.z = 1100.0f;
                            slot->step = 2;
                        }
                        break;
                    case 2:
                        break;
                }
            }
            waiting = 0;
            if (obj->work[0] == 3) {
                for (i = 0; i < 4; i++) {
                    other = &stackedDeck_players[i];
                    otherObj = other->obj;
                    if (other->step != 2) {
                        if (stackedDeck_lastInLine >= otherObj->work[1]) {
                            waiting = 1;
                        }
                    }
                }
                if (waiting == 0) {
                    for (i = 0; i < 4; i++) {
                        other = &stackedDeck_players[i];
                        other->step = 0;
                        stackedDeck_lineSpotTaken[i] = 0;
                    }
                    stackedDeck_finishedPhase = 10;
                }
            }
            break;
        case 11:
            if (obj->work[1] == 0) {
                character = &stackedDeck_characters[2];
                characterObj = character->obj;
                switch (slot->step) {
                    case 0:
                        data->speed = 0;
                        data->facing = 0.0f;
                        if (character->charState == 2 && slot->motion != 41) {
                            MgPlayerMotionSet(obj, 41);
                            slot->motion = 41;
                            slot->place = stackedDeck_lastInLine;
                        }
                        if (characterObj->trans.x > obj->trans.x) {
                            slot->flyDir = 1;
                        } else {
                            slot->flyDir = 2;
                        }
                        if (character->charState >= 5) {
                            slot->step = 1;
                            MgPlayerMotionSet(obj, 18);
                            slot->motion = 18;
                            Hu3DMotionTimeSet(obj->model[0], 0.0f);
                            Hu3DMotionSpeedSet(obj->model[0], 0.0f);
                            slot->launchSpeed = 50.0f;
                            stackedDeck_hitEffectState = 1;
                        }
                        break;
                    case 1:
                        if (stackedDeck_launchSfxPlayed == 0) {
                            stackedDeck_launchSfxPlayed = 1;
                            CharFXPlayPlayer(0x286, obj->work[0]);
                            HuAudFXPlay(0x44A);
                        }
                        obj->trans.y = slot->launchHeight = stackedDeck_ApplyVelocity(slot->launchHeight, &slot->launchSpeed, 0.05f);
                        if (slot->flyDir == 1) {
                            obj->trans.x -= 20.0f;
                        } else {
                            obj->trans.x += 20.0f;
                        }
                        obj->trans.z += 20.0f;
                        obj->rot.y = stackedDeck_AddAngle(obj->rot.y, 66.0f);
                        obj->rot.x = stackedDeck_AddAngle(obj->rot.x, 66.0f);
                        if (obj->trans.y > 3000.0f) {
                            obj->trans.x = 3000.0f;
                            slot->step = 2;
                            obj->trans.y = 0.0f;
                        }
                        break;
                    case 2:
                        if (character->charState == 7) {
                            slot->step = 0;
                            stackedDeck_finishedPhase = 11;
                            character->charState = 0;
                            slot->motion = 0;
                        }
                        break;
                }
            } else if (stackedDeck_lastInLine >= obj->work[1]) {
                for (i = 0; i < 4; i++) {
                    other = &stackedDeck_players[i];
                    otherObj = other->obj;
                    if (otherObj->work[1] == 0) {
                        break;
                    }
                }
                if (other->step > 0) {
                    if (obj->work[1] == 1) {
                        if (obj->trans.z > 800.0f) {
                            D_800D20A1_main[obj->work[3]] = 60;
                        }
                    } else if ((obj->work[1] - 2) * 140.0f < obj->trans.x) {
                        D_800CBB6E_main[obj->work[3]] = -60;
                    } else {
                        obj->trans.x = (obj->work[1] - 2) * 140.0f;
                        data->facing = 180.0f;
                    }
                }
            }
            if (obj->work[0] == 3 && stackedDeck_finishedPhase == 11) {
                for (i = 0; i < 4; i++) {
                    other = &stackedDeck_players[i];
                    otherObj = other->obj;
                    if (otherObj->work[1] == 0) {
                        otherObj->work[1] = 99;
                    } else if (stackedDeck_lastInLine >= otherObj->work[1]) {
                        otherObj->work[1]--;
                    }
                }
                stackedDeck_lastInLine--;
            }
            break;
        case 14:
        case 15:
            if (obj->work[1] == 0) {
                character = &stackedDeck_characters[2];
                characterObj = character->obj;
                switch (slot->step) {
                    case 0:
                        data->speed = 0;
                        data->facing = 0.0f;
                        if (character->charState == 2 && slot->motion != 41) {
                            MgPlayerMotionSet(obj, 41);
                            slot->motion = 41;
                            slot->place = stackedDeck_lastInLine;
                        }
                        if (characterObj->trans.x > obj->trans.x) {
                            slot->flyDir = 1;
                        } else {
                            slot->flyDir = 2;
                        }
                        if (character->charState >= 5) {
                            slot->step = 1;
                            MgPlayerMotionSet(obj, 18);
                            slot->motion = 18;
                            Hu3DMotionTimeSet(obj->model[0], 0.0f);
                            Hu3DMotionSpeedSet(obj->model[0], 0.0f);
                            slot->launchSpeed = 50.0f;
                            stackedDeck_hitEffectState = 1;
                            stackedDeck_lastHitStarted = 1;
                        }
                        break;
                    case 1:
                        if (stackedDeck_launchSfxPlayed == 0) {
                            stackedDeck_launchSfxPlayed = 1;
                            CharFXPlayPlayer(0x286, obj->work[0]);
                            HuAudFXPlay(0x44A);
                        }
                        obj->trans.y = slot->launchHeight = stackedDeck_ApplyVelocity(slot->launchHeight, &slot->launchSpeed, 0.05f);
                        if (slot->flyDir == 1) {
                            obj->trans.x -= 20.0f;
                        } else {
                            obj->trans.x += 20.0f;
                        }
                        obj->trans.z += 20.0f;
                        obj->rot.y = stackedDeck_AddAngle(obj->rot.y, 66.0f);
                        obj->rot.x = stackedDeck_AddAngle(obj->rot.x, 66.0f);
                        if (obj->trans.y > 3000.0f) {
                            obj->trans.x = 3000.0f;
                            slot->step = 2;
                        }
                        break;
                    case 2:
                        break;
                }
            } else if (stackedDeck_lastInLine >= obj->work[1]) {
                if (stackedDeck_phase == 15) {
                    if (data->facing <= 20.0f || data->facing >= 340.0f) {
                        data->facing = 0.0f;
                        MgPlayerMotionSet(obj, 2);
                        obj->motion[0] = obj->motion[43];
                        MgPlayerMotionSet(obj, 0);
                        slot->motion = 0;
                    } else {
                        data->facing = stackedDeck_AddAngle(data->facing, 15.0f);
                        if (slot->motion != 2) {
                            MgPlayerMotionSet(obj, 2);
                            obj->motion[43] = obj->motion[0];
                            obj->motion[0] = obj->motion[2];
                            slot->motion = 2;
                        }
                    }
                }
            }
            break;
        case 16:
        case 17:
            if (obj->work[1] == 0) {
                character = &stackedDeck_characters[2];
                characterObj = character->obj;
                switch (slot->step) {
                    case 0:
                        data->speed = 0;
                        data->facing = 0.0f;
                        if (character->charState == 2 && slot->motion != 41) {
                            MgPlayerMotionSet(obj, 41);
                            slot->motion = 41;
                            slot->place = stackedDeck_lastInLine;
                        }
                        if (characterObj->trans.x > obj->trans.x) {
                            slot->flyDir = 1;
                        } else {
                            slot->flyDir = 2;
                        }
                        if (character->charState >= 5) {
                            slot->step = 1;
                            MgPlayerMotionSet(obj, 18);
                            slot->motion = 18;
                            Hu3DMotionTimeSet(obj->model[0], 0.0f);
                            Hu3DMotionSpeedSet(obj->model[0], 0.0f);
                            slot->launchSpeed = 50.0f;
                            stackedDeck_hitEffectState = 1;
                            stackedDeck_lastHitStarted = 1;
                        }
                        break;
                    case 1:
                        if (stackedDeck_launchSfxPlayed == 0) {
                            stackedDeck_launchSfxPlayed = 1;
                            CharFXPlayPlayer(0x286, obj->work[0]);
                            HuAudFXPlay(0x44A);
                        }
                        obj->trans.y = slot->launchHeight = stackedDeck_ApplyVelocity(slot->launchHeight, &slot->launchSpeed, 0.05f);
                        if (slot->flyDir == 1) {
                            obj->trans.x -= 20.0f;
                        } else {
                            obj->trans.x += 20.0f;
                        }
                        obj->trans.z += 20.0f;
                        obj->rot.y = stackedDeck_AddAngle(obj->rot.y, 66.0f);
                        obj->rot.x = stackedDeck_AddAngle(obj->rot.x, 66.0f);
                        if (obj->trans.y > 3000.0f) {
                            obj->trans.x = 3000.0f;
                            slot->step = 2;
                        }
                        break;
                    case 2:
                        if (character->charState == 7) {
                            slot->step = 0;
                            stackedDeck_finishedPhase = 11;
                            character->charState = 0;
                            slot->motion = 0;
                        }
                        break;
                }
            } else if (stackedDeck_lastInLine >= obj->work[1]) {
                if (data->facing <= 20.0f || data->facing >= 340.0f) {
                    data->facing = 0.0f;
                    if (slot->motion != 13 && stackedDeck_phaseTimer >= 0) {
                        obj->motion[0] = obj->motion[43];
                        MgPlayerMotionSet(obj, 13);
                        slot->motion = 13;
                        slot->place = 0;
                        CharVoicePlay((stackedDeck_charVoiceBanks[GwPlayer[obj->work[0]].chr] << 16) | 0x30);
                    }
                } else {
                    data->facing = stackedDeck_AddAngle(data->facing, 15.0f);
                    if (slot->motion != 2) {
                        MgPlayerMotionSet(obj, 2);
                        obj->motion[43] = obj->motion[0];
                        obj->motion[0] = obj->motion[2];
                        slot->motion = 2;
                    }
                }
            }
            break;
    }
    if (stackedDeck_phase == 7) {
        D_800EB744_minigame = 1.7f;
    } else {
        D_800EB744_minigame = 1.3f;
    }
    if (stackedDeck_lastInLine < obj->work[1]) {
        stackedDeck_ClearPadInput(obj->work[0]);
        data->speed = 0;
    }
    MgPlayerMain(obj);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 1.0f, obj->trans.z);
    if (obj->trans.x >= 3000.0f) {
        obj->trans.y = obj->work[0] * 500.0f + 100.0f;
    }
    if (obj->trans.z < -500.0f) {
        obj->trans.z = -499.0f;
    }
}

extern s32 D_800A178C_main[][6];
extern s32 D_800EBE24_minigame;
void MgPhysicsInit(void);
void MgPlayerCreate(omObjData *, s32, s32, u16, s32, s32);
void MgPlayerMotionRegister(omObjData *, s32, s32, s32, s32);
void MgPlayerMotionRegisterData(omObjData *, s32, s32, s32, s32);
void MgPlayerHitFlagSet(omObjData *, s32, s32);

// Load a player. The fourth one also works out the turn order and lines everyone up.
void stackedDeck_InitPlayer(omObjData *obj) {
    s32 values[4];
    StackedDeckPlayer *slot = &stackedDeck_players[obj->work[0]];
    u16 chr = GwPlayer[obj->work[0]].chr;
    s32 model = D_800A178C_main[chr][0];
    s32 motion = D_800A178C_main[chr][1];
    StackedDeckPlayerData *data;
    omObjData *player;
    StackedDeckPlayer *other;
    s16 pick;
    s16 rank;
    s16 i;
    s16 j;

    MgPhysicsInit();
    MgPlayerCreate(obj, model, motion, obj->work[0], 0x2B9, 0x2A9);
    data = obj->data;
    data->unkEC = 0;
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelAttrChange(obj->model[1], 0x60, 0x20);
    Hu3DModelAttrChange(obj->model[1], 0x180, 0x80);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    obj->model[7] = ModelRead3(8, 0x2BD);
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 1, HuCharDataIdGet(chr, 1), 1, 0);
    MgPlayerMotionRegisterData(obj, 2, HuCharDataIdGet(chr, 2), 1, 0);
    MgPlayerMotionRegisterData(obj, 6, HuCharDataIdGet(chr, 4), 1, 0x13);
    MgPlayerMotionRegisterData(obj, 8, HuCharDataIdGet(chr, 6), 1, 0x1B);
    MgPlayerMotionRegisterData(obj, 0x12, HuCharDataIdGet(chr, 0xF), 2, 0);
    MgPlayerMotionRegister(obj, 0x15, HuCharDataIdGet(chr, 0x1F), 0, 0);
    MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x30), 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0x27, HuCharDataIdGet(chr, 0x33), 2, 0);
    MgPlayerMotionRegisterData(obj, 0x28, HuCharDataIdGet(chr, 0x7A), 2, 0);
    MgPlayerMotionRegisterData(obj, 0x29, HuCharDataIdGet(chr, 0x37), 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0x2A, HuCharDataIdGet(chr, 0x70), 1, 0);
    slot->motion = 0;
    MgPlayerMotionSet(obj, 0);
    D_800EBE24_minigame = 1;
    if (obj->work[0] == 3) {
        for (i = 0; i < 4; i++) {
            other = &stackedDeck_players[i];
            player = other->obj;
            for (j = 0; j < 4; j++) {
                values[j] = GwPlayer[j].coin;
            }
            for (j = 0, rank = 0; j < 4; j++) {
                if (j != player->work[0] && values[player->work[0]] < values[j]) {
                    rank++;
                }
            }
            stackedDeck_coinRanks[i] = rank;
        }
        for (i = 0; i < 4; i++) {
            other = &stackedDeck_players[i];
            player = other->obj;
            for (j = 0; j < 4; j++) {
                values[j] = GwPlayer[j].star;
            }
            for (j = 0, rank = 0; j < 4; j++) {
                if (j != player->work[0]) {
                    if (values[player->work[0]] < values[j]) {
                        rank++;
                    } else if (values[player->work[0]] == values[j] && stackedDeck_coinRanks[i] > stackedDeck_coinRanks[j]) {
                        rank++;
                    }
                }
            }
            stackedDeck_turnRanks[i] = rank;
        }
        for (i = 0; i < 4; i++) {
            other = &stackedDeck_players[i];
            player = other->obj;
            rank = stackedDeck_turnRanks[i];
            player->work[1] = rank;
            stackedDeck_rankPlayers[rank][stackedDeck_rankCounts[rank]] = player->work[0];
            stackedDeck_rankCounts[rank]++;
        }
        for (i = 0; i < 4;) {
            if (stackedDeck_rankCounts[i] >= 2) {
                pick = (u8)stackedDeck_Rand(stackedDeck_rankCounts[i]);
                player = stackedDeck_players[stackedDeck_rankPlayers[i][pick]].obj;
                player->work[1] += stackedDeck_rankCounts[i] - 1;
                stackedDeck_rankCounts[i]--;
                for (j = pick; j < 3; j++) {
                    stackedDeck_rankPlayers[i][j] = stackedDeck_rankPlayers[i][j + 1];
                }
                if (stackedDeck_rankCounts[i] == 1) {
                    i++;
                }
            } else {
                i++;
            }
        }
        for (i = 0; i < 4; i++) {
            other = &stackedDeck_players[i];
            player = other->obj;
            player->trans.x = player->work[1] * 140.0f;
            player->trans.y = 0.0f;
            player->trans.z = 1100.0f;
            Hu3DModelPosSet(player->model[0], player->trans.x, player->trans.y, player->trans.z);
            Hu3DModelPosSet(player->model[1], player->trans.x, player->trans.y, player->trans.z);
        }
    }
    MgPlayerHitFlagSet(obj, 0, 2);
    stackedDeck_ClearPadInput(obj->work[0]);
    data->facing = obj->rot.y = 180.0f;
    obj->func = stackedDeck_UpdatePlayer;
}

// Create the four player objects.
void stackedDeck_CreatePlayers(void) {
    u16 type;
    StackedDeckPlayer *slot;
    s16 i;
    omObjData *obj;

    for (i = 0; i < 4; i++) {
        switch (i) {
            case 0:
                type = 0;
                break;
            case 1:
                type = 1;
                break;
            case 2:
                type = 2;
                break;
            case 3:
                type = 3;
                break;
            default:
                type = 0;
                break;
        }
        slot = &stackedDeck_players[i];
        obj = omAddObj(500, 9, 60, -1, stackedDeck_InitPlayer);
        obj->work[0] = type;
        obj->work[3] = GwPlayer[type].pad;
        slot->obj = obj;
        D_800EC598_minigame[(u16)D_800EC280_minigame] = obj;
        D_800EC280_minigame++;
    }
}

// Deal, shuffle, flip and remove one card according to the game phase.
void stackedDeck_UpdateCard(omObjData *obj) {
    StackedDeckCard *card;
    StackedDeckCard *other;
    omObjData *otherObj;
    s16 i;
    u8 busy;
    f32 targetZ;
    s16 spot;

    card = &stackedDeck_cards[obj->work[0]];
    switch (stackedDeck_phase) {
        case 1:
            switch (card->inPlay) {
                case 0:
                    for (i = 0; i < 12; i++) {
                        if (stackedDeck_spotTaken[i] == 0) {
                            if (i == 0 || i == 1 || i == 4 || i == 5 || i == 8 || i == 9) {
                                obj->trans.x = -1200.0f;
                            } else {
                                obj->trans.x = 1200.0f;
                            }
                            obj->trans.y = (obj->work[0] + 1) * 2;
                            obj->trans.z = stackedDeck_cardSpots[i].z;
                            card->spot = i;
                            stackedDeck_spotTaken[i] = 1;
                            break;
                        }
                    }
                    switch (stackedDeck_shuffleCount) {
                        case 0:
                            if (stackedDeck_dealtCount < 6) {
                                stackedDeck_SetCardFace(obj, 0);
                                obj->work[1] = 1;
                                stackedDeck_toadCardCount++;
                            }
                            if (stackedDeck_dealtCount >= 6 && stackedDeck_dealtCount < 8) {
                                stackedDeck_SetCardFace(obj, 1);
                                obj->work[1] = 2;
                                stackedDeck_booCardCount++;
                            }
                            if (stackedDeck_dealtCount >= 8) {
                                stackedDeck_SetCardFace(obj, 2);
                                obj->work[1] = 3;
                                stackedDeck_bowserCardCount++;
                            }
                            break;
                        case 1:
                            if (stackedDeck_dealtCount < 4) {
                                stackedDeck_SetCardFace(obj, 0);
                                obj->work[1] = 1;
                                stackedDeck_toadCardCount++;
                            }
                            if (stackedDeck_dealtCount >= 4 && stackedDeck_dealtCount < 7) {
                                stackedDeck_SetCardFace(obj, 2);
                                obj->work[1] = 3;
                                stackedDeck_bowserCardCount++;
                            }
                            if (stackedDeck_dealtCount >= 7) {
                                stackedDeck_SetCardFace(obj, 1);
                                obj->work[1] = 2;
                                stackedDeck_booCardCount++;
                            }
                            break;
                        case 2:
                            if (stackedDeck_dealtCount < 3) {
                                stackedDeck_SetCardFace(obj, 0);
                                obj->work[1] = 1;
                                stackedDeck_toadCardCount++;
                            }
                            if (stackedDeck_dealtCount >= 3) {
                                stackedDeck_SetCardFace(obj, 2);
                                obj->work[1] = 3;
                                stackedDeck_bowserCardCount++;
                            }
                            break;
                        case 3:
                            if (stackedDeck_dealtCount < 2) {
                                stackedDeck_SetCardFace(obj, 0);
                                obj->work[1] = 1;
                                stackedDeck_toadCardCount++;
                            }
                            if (stackedDeck_dealtCount >= 2) {
                                stackedDeck_SetCardFace(obj, 2);
                                obj->work[1] = 3;
                                stackedDeck_bowserCardCount++;
                            }
                            break;
                        case 4:
                            if (stackedDeck_dealtCount < 1) {
                                stackedDeck_SetCardFace(obj, 0);
                                obj->work[1] = 1;
                                stackedDeck_toadCardCount++;
                            }
                            if (stackedDeck_dealtCount >= 1) {
                                stackedDeck_SetCardFace(obj, 2);
                                obj->work[1] = 3;
                                stackedDeck_bowserCardCount++;
                            }
                            break;
                    }
                    stackedDeck_dealtCount++;
                    Hu3DModelAttrChange(obj->model[0], 4, 0);
                    Hu3DModelAttrChange(obj->model[1], 4, 0);
                    Hu3DModelAttrChange(obj->model[2], 4, 0);
                    card->inPlay = 1;
                    card->faceUp = 1;
                    break;
                case 1:
                    if (card->spot == 0 || card->spot == 1 || card->spot == 4 || card->spot == 5 || card->spot == 8 || card->spot == 9) {
                        if (obj->trans.x < stackedDeck_cardSpots[card->spot].x) {
                            obj->trans.x += 50.0f;
                        } else {
                            obj->trans.x = stackedDeck_cardSpots[card->spot].x;
                            if (obj->trans.y > 0.0f) {
                                obj->trans.y -= 5.0f;
                            }
                            if (obj->trans.y < 0.0f) {
                                obj->trans.y = 0.0f;
                            }
                        }
                    } else {
                        if (obj->trans.x > stackedDeck_cardSpots[card->spot].x) {
                            obj->trans.x -= 50.0f;
                        } else {
                            obj->trans.x = stackedDeck_cardSpots[card->spot].x;
                            if (obj->trans.y > 0.0f) {
                                obj->trans.y -= 5.0f;
                            }
                            if (obj->trans.y < 0.0f) {
                                obj->trans.y = 0.0f;
                            }
                        }
                    }
                    if (obj->work[0] == 11) {
                        if (stackedDeck_cardSfxState == 0) {
                            HuAudFXPlay(0x447);
                            stackedDeck_cardSfxState = 1;
                        }
                        busy = 0;
                        for (i = 0; i < 12; i++) {
                            other = &stackedDeck_cards[i];
                            otherObj = other->obj;
                            if (otherObj->trans.x != stackedDeck_cardSpots[other->spot].x || otherObj->trans.y != 0.0f) {
                                busy = 1;
                            }
                        }
                        if (!busy) {
                            stackedDeck_finishedPhase = 1;
                            stackedDeck_dealtCount = 0;
                            stackedDeck_cardSfxState = 0;
                        }
                    }
                    break;
            }
            break;
        case 2:
            switch (card->cardStep) {
                case 0:
                    if (card->faceUp == 1) {
                        if (stackedDeck_cardSfxState == 0) {
                            HuAudFXPlay(0x44F);
                            stackedDeck_cardSfxState = 1;
                        }
                        if (card->velY > 0.0f) {
                            card->shadowScaleZ -= 0.02;
                        } else if (card->velY < 0.0f) {
                            card->shadowScaleZ += 0.02;
                        }
                        card->flipAngle += 8.0f;
                        obj->trans.y = stackedDeck_ApplyVelocity(obj->trans.y, &card->velY, 1.0f);
                        if (card->flipAngle > 180.0f) {
                            card->flipAngle = 180.0f;
                        }
                        if (obj->trans.y <= 0.0f) {
                            obj->trans.y = 0.0f;
                            card->shadowScaleZ = 1.0f;
                            if (card->backAlpha < 0xFF) {
                                if (stackedDeck_cardSfxState == 1) {
                                    HuAudFXPlay(0x450);
                                    stackedDeck_cardSfxState = 2;
                                }
                                card->backAlpha += 7;
                            } else {
                                card->velY = 15.0f;
                                card->cardStep = 1;
                            }
                        }
                        if (card->flipAngle < 90.0f) {
                            card->shadowScaleX -= 0.05f;
                            card->shadowAlpha -= 3;
                        } else if (card->flipAngle > 90.0f) {
                            card->shadowScaleX += 0.05f;
                            card->shadowAlpha += 3;
                        }
                    } else {
                        card->cardStep = 1;
                    }
                    break;
                case 1:
                    if (card->faceUp == 1) {
                        if (stackedDeck_cardSfxState == 2) {
                            HuAudFXPlay(0x44F);
                            stackedDeck_cardSfxState = 0;
                        }
                        if (card->velY > 0.0f) {
                            card->shadowScaleZ -= 0.02;
                        } else if (card->velY < 0.0f) {
                            card->shadowScaleZ += 0.02;
                        }
                        card->flipAngle -= 8.0f;
                        obj->trans.y = stackedDeck_ApplyVelocity(obj->trans.y, &card->velY, 1.0f);
                        if (card->flipAngle < 0.0f) {
                            card->flipAngle = 0.0f;
                        }
                        if (obj->trans.y <= 0.0f) {
                            obj->trans.y = 0.0f;
                            card->shadowScaleZ = 1.0f;
                            card->velY = 15.0f;
                        }
                        if (card->flipAngle > 90.0f) {
                            card->shadowScaleX -= 0.05f;
                            card->shadowAlpha -= 3;
                        } else if (card->flipAngle < 90.0f) {
                            card->shadowScaleX += 0.05f;
                            card->shadowAlpha += 3;
                        }
                    }
                    busy = 0;
                    if (obj->work[0] == 11) {
                        for (i = 0; i < 12; i++) {
                            other = &stackedDeck_cards[i];
                            otherObj = other->obj;
                            if (other->cardStep != 1 || otherObj->trans.y != 0.0f || other->flipAngle != 0.0f) {
                                busy = 1;
                            }
                        }
                        if (!busy) {
                            for (i = 0; i < 12; i++) {
                                other = &stackedDeck_cards[i];
                                other->cardStep = 2;
                                other->faceUp = 0;
                                other->spot = 0;
                                stackedDeck_spotTaken[i] = 0;
                            }
                        }
                    }
                    break;
                case 2:
                    if (obj->work[0] == 11 && stackedDeck_cardSfxState == 0) {
                        stackedDeck_cardSfxState = 1;
                        HuAudFXPlay(0x447);
                    }
                    if (obj->trans.y < (obj->work[0] + 1) * 2) {
                        obj->trans.y += 1.0f;
                    } else {
                        obj->trans.y = (obj->work[0] + 1) * 2;
                        {
                            f32 target = stackedDeck_cardSpots[0].x;
                            if (target < obj->trans.x) {
                                obj->trans.x -= 50.0f;
                            } else {
                                obj->trans.x = target;
                            }
                        }
                        {
                            f32 target = stackedDeck_cardSpots[0].z;
                            if (target < obj->trans.z) {
                                obj->trans.z -= 50.0f;
                            } else {
                                obj->trans.z = target;
                            }
                        }
                    }
                    busy = 0;
                    if (obj->work[0] == 11) {
                        for (i = 0; i < 12; i++) {
                            other = &stackedDeck_cards[i];
                            otherObj = other->obj;
                            if (other->cardStep != 2 || otherObj->trans.x != stackedDeck_cardSpots[0].x || otherObj->trans.z != stackedDeck_cardSpots[0].z) {
                                busy = 1;
                            }
                        }
                        if (!busy) {
                            for (i = 0; i < 12; i++) {
                                other = &stackedDeck_cards[i];
                                other->cardStep = 3;
                                stackedDeck_cardSfxState = 0;
                            }
                        }
                    }
                    break;
                case 3:
                    if (obj->work[0] == 11 && stackedDeck_cardSfxState == 0) {
                        stackedDeck_cardSfxState = 1;
                        HuAudFXPlay(0x448);
                    }
                    if (obj->trans.y == 2.0f) {
                        stackedDeck_topCard = obj->work[0];
                        {
                            f32 target = stackedDeck_cardSpots[1].x;
                            if (obj->trans.x < target) {
                                obj->trans.x += 50.0f;
                            } else {
                                obj->trans.x = target;
                            }
                        }
                        {
                            f32 target = stackedDeck_cardSpots[1].z;
                            if (obj->trans.z < target) {
                                obj->trans.z += 50.0f;
                            } else {
                                obj->trans.z = target;
                            }
                        }
                        if (obj->trans.x == stackedDeck_cardSpots[1].x && obj->trans.z == stackedDeck_cardSpots[1].z) {
                            stackedDeck_topCardMoved++;
                            for (i = 0; i < 12; i++) {
                                other = &stackedDeck_cards[i];
                                other->cardStep = 4;
                            }
                        }
                    }
                    break;
                case 4:
                    if (obj->work[0] != stackedDeck_topCard) {
                        obj->trans.y -= 2.0f;
                        card->cardStep = 5;
                    } else if (obj->trans.y < 26.0f) {
                        obj->trans.y += 5.0f;
                    } else {
                        obj->trans.y = 26.0f;
                        {
                            f32 target = stackedDeck_cardSpots[0].x;
                            if (target < obj->trans.x) {
                                obj->trans.x -= 50.0f;
                            } else {
                                obj->trans.x = target;
                            }
                        }
                        {
                            f32 target = stackedDeck_cardSpots[0].z;
                            if (target < obj->trans.z) {
                                obj->trans.z -= 50.0f;
                            } else {
                                obj->trans.z = target;
                            }
                        }
                        if (obj->trans.x == stackedDeck_cardSpots[0].x && obj->trans.z == stackedDeck_cardSpots[0].z) {
                            card->cardStep = 5;
                        }
                    }
                    break;
                case 5:
                    busy = 0;
                    if (obj->work[0] == 11) {
                        for (i = 0; i < 12; i++) {
                            other = &stackedDeck_cards[i];
                            otherObj = other->obj;
                            if (other->cardStep != 5 || otherObj->trans.x != stackedDeck_cardSpots[0].x || otherObj->trans.z != stackedDeck_cardSpots[0].z) {
                                busy = 1;
                            }
                        }
                        if (!busy) {
                            for (i = 0; i < 12; i++) {
                                other = &stackedDeck_cards[i];
                                if (stackedDeck_topCardMoved > 0) {
                                    other->cardStep = 6;
                                    if (i == 11) {
                                        stackedDeck_topCardMoved = 0;
                                    }
                                    stackedDeck_cardSfxState = 0;
                                } else {
                                    other->cardStep = 3;
                                }
                            }
                        }
                    }
                    break;
                case 6:
                    spot = (u8)(rand8() % 12);
                    while (TRUE) {
                        if (stackedDeck_spotTaken[spot] == 0) {
                            card->spot = spot;
                            stackedDeck_spotTaken[spot] = 1;
                            card->cardStep = 7;
                            break;
                        }
                        spot++;
                        if (spot >= 12) {
                            spot = 0;
                        }
                    }
                    break;
                case 7:
                    if (obj->work[0] == 11 && stackedDeck_cardSfxState == 0) {
                        stackedDeck_cardSfxState = 1;
                        HuAudFXPlay(0x449);
                    }
                    obj->trans.x = (stackedDeck_cardSpots[card->spot].x > obj->trans.x) ? obj->trans.x + 50.0f : stackedDeck_cardSpots[card->spot].x;
                    if (stackedDeck_cardSpots[card->spot].z > obj->trans.z) {
                        obj->trans.z += 50.0f;
                    } else {
                        obj->trans.z = stackedDeck_cardSpots[card->spot].z;
                    }
                    if (obj->trans.x == stackedDeck_cardSpots[card->spot].x && obj->trans.z == stackedDeck_cardSpots[card->spot].z) {
                        if (obj->trans.y > 0.0f) {
                            obj->trans.y -= 5.0f;
                        }
                        if (obj->trans.y < 0.0f) {
                            obj->trans.y = 0.0f;
                        }
                    }
                    busy = 0;
                    if (obj->work[0] == 11) {
                        for (i = 0; i < 12; i++) {
                            other = &stackedDeck_cards[i];
                            otherObj = other->obj;
                            if (other->cardStep != 7 || otherObj->trans.x != stackedDeck_cardSpots[other->spot].x || otherObj->trans.z != stackedDeck_cardSpots[other->spot].z || otherObj->trans.y != 0.0f) {
                                busy = 1;
                            }
                        }
                        if (!busy) {
                            for (i = 0; i < 12; i++) {
                                other = &stackedDeck_cards[i];
                                other->cardStep = 0;
                            }
                            stackedDeck_finishedPhase = 2;
                        }
                    }
                    break;
            }
            break;
        case 3:
            switch (card->cardStep) {
                case 0:
                    if (card->faceUp == 1) {
                        if (stackedDeck_cardSfxState == 0) {
                            HuAudFXPlay(0x44F);
                            stackedDeck_cardSfxState = 1;
                        }
                        if (card->velY > 0.0f) {
                            card->shadowScaleZ -= 0.02;
                        } else if (card->velY < 0.0f) {
                            card->shadowScaleZ += 0.02;
                        }
                        card->flipAngle += 8.0f;
                        obj->trans.y = stackedDeck_ApplyVelocity(obj->trans.y, &card->velY, 1.0f);
                        if (card->flipAngle > 180.0f) {
                            card->flipAngle = 180.0f;
                        }
                        if (obj->trans.y <= 0.0f) {
                            obj->trans.y = 0.0f;
                            card->shadowScaleZ = 1.0f;
                            if (card->backAlpha < 0xFF) {
                                if (stackedDeck_cardSfxState == 1) {
                                    HuAudFXPlay(0x450);
                                    stackedDeck_cardSfxState = 2;
                                }
                                card->backAlpha += 7;
                            } else {
                                card->velY = 15.0f;
                                card->cardStep = 1;
                            }
                        }
                        if (card->flipAngle < 90.0f) {
                            card->shadowScaleX -= 0.05f;
                            card->shadowAlpha -= 3;
                        } else if (card->flipAngle > 90.0f) {
                            card->shadowScaleX += 0.05f;
                            card->shadowAlpha += 3;
                        }
                    } else {
                        card->cardStep = 1;
                    }
                    break;
                case 1:
                    if (card->faceUp == 1) {
                        if (stackedDeck_cardSfxState == 2) {
                            HuAudFXPlay(0x44F);
                            stackedDeck_cardSfxState = 0;
                        }
                        if (card->velY > 0.0f) {
                            card->shadowScaleZ -= 0.02;
                        } else if (card->velY < 0.0f) {
                            card->shadowScaleZ += 0.02;
                        }
                        card->flipAngle -= 8.0f;
                        obj->trans.y = stackedDeck_ApplyVelocity(obj->trans.y, &card->velY, 1.0f);
                        if (card->flipAngle < 0.0f) {
                            card->flipAngle = 0.0f;
                        }
                        if (obj->trans.y <= 0.0f) {
                            obj->trans.y = 0.0f;
                            card->shadowScaleZ = 1.0f;
                            card->velY = 15.0f;
                        }
                        if (card->flipAngle > 90.0f) {
                            card->shadowScaleX -= 0.05f;
                            card->shadowAlpha -= 3;
                        } else if (card->flipAngle < 90.0f) {
                            card->shadowScaleX += 0.05f;
                            card->shadowAlpha += 3;
                        }
                    }
                    busy = 0;
                    if (obj->work[0] == 11) {
                        for (i = 0; i < 12; i++) {
                            other = &stackedDeck_cards[i];
                            otherObj = other->obj;
                            if (other->cardStep != 1 || otherObj->trans.y != 0.0f || other->flipAngle != 0.0f) {
                                busy = 1;
                            }
                        }
                        if (!busy) {
                            for (i = 0; i < 12; i++) {
                                other = &stackedDeck_cards[i];
                                other->cardStep = 2;
                                other->faceUp = 0;
                                stackedDeck_spotTaken[i] = 0;
                            }
                        }
                    }
                    break;
                case 2:
                    if (obj->work[0] == 11 && stackedDeck_cardSfxState == 0) {
                        stackedDeck_cardSfxState = 1;
                        HuAudFXPlay(0x447);
                    }
                    if (obj->trans.y < (obj->work[0] + 1) * 2) {
                        obj->trans.y += 1.0f;
                    } else {
                        obj->trans.y = (obj->work[0] + 1) * 2;
                        if (card->spot == 0 || card->spot == 1 || card->spot == 4 || card->spot == 5 || card->spot == 8 || card->spot == 9) {
                            {
                                f32 target = stackedDeck_cardSpots[5].x;
                                if (obj->trans.x < target) {
                                    obj->trans.x += 40.0f;
                                } else {
                                    obj->trans.x = target;
                                }
                            }
                            if (stackedDeck_cardSpots[5].z < obj->trans.z) {
                                obj->trans.z -= 40.0f;
                            } else if (obj->trans.z < stackedDeck_cardSpots[5].z) {
                                obj->trans.z += 40.0f;
                            }
                            targetZ = stackedDeck_cardSpots[5].z;
                        } else {
                            {
                                f32 target = stackedDeck_cardSpots[6].x;
                                if (target < obj->trans.x) {
                                    obj->trans.x -= 40.0f;
                                } else {
                                    obj->trans.x = target;
                                }
                            }
                            if (stackedDeck_cardSpots[6].z < obj->trans.z) {
                                obj->trans.z -= 40.0f;
                            } else if (obj->trans.z < stackedDeck_cardSpots[6].z) {
                                obj->trans.z += 40.0f;
                            }
                            targetZ = stackedDeck_cardSpots[6].z;
                        }
                        if (targetZ - 30.0f < obj->trans.z && obj->trans.z < targetZ + 30.0f) {
                            obj->trans.z = targetZ;
                        }
                    }
                    busy = 0;
                    if (obj->work[0] == 11) {
                        for (i = 0; i < 12; i++) {
                            other = &stackedDeck_cards[i];
                            otherObj = other->obj;
                            if (other->spot == 0 || other->spot == 1 || other->spot == 4 || other->spot == 5 || other->spot == 8 || other->spot == 9) {
                                if (other->cardStep != 2 || otherObj->trans.x != stackedDeck_cardSpots[5].x || otherObj->trans.z != stackedDeck_cardSpots[5].z) {
                                    busy = 1;
                                }
                            } else {
                                if (other->cardStep != 2 || otherObj->trans.x != stackedDeck_cardSpots[6].x || otherObj->trans.z != stackedDeck_cardSpots[6].z) {
                                    busy = 1;
                                }
                            }
                        }
                        if (!busy) {
                            for (i = 0; i < 12; i++) {
                                other = &stackedDeck_cards[i];
                                other->cardStep = 3;
                                stackedDeck_cardSfxState = 0;
                                if (other->spot == 0 || other->spot == 1 || other->spot == 4 || other->spot == 5 || other->spot == 8 || other->spot == 9) {
                                    other->spot = 5;
                                } else {
                                    other->spot = 6;
                                }
                            }
                        }
                    }
                    break;
                case 3:
                    if (obj->work[0] == 11 && stackedDeck_cardSfxState == 0) {
                        stackedDeck_cardSfxState = 1;
                        HuAudFXPlay(0x448);
                    }
                    if (card->spot == 5) {
                        {
                            f32 target = stackedDeck_cardSpots[6].x;
                            if (obj->trans.x < target) {
                                obj->trans.x += 40.0f;
                            } else {
                                obj->trans.x = target;
                            }
                        }
                    }
                    busy = 0;
                    if (obj->work[0] == 11) {
                        for (i = 0; i < 12; i++) {
                            other = &stackedDeck_cards[i];
                            otherObj = other->obj;
                            if (other->cardStep != 3 || otherObj->trans.x != stackedDeck_cardSpots[6].x) {
                                busy = 1;
                            }
                        }
                        if (!busy) {
                            for (i = 0; i < 12; i++) {
                                other = &stackedDeck_cards[i];
                                other->cardStep = 4;
                            }
                        }
                    }
                    break;
                case 4:
                    if (card->spot == 6) {
                        {
                            f32 target = stackedDeck_cardSpots[5].x;
                            if (target < obj->trans.x) {
                                obj->trans.x -= 40.0f;
                            } else {
                                obj->trans.x = target;
                            }
                        }
                    }
                    busy = 0;
                    if (obj->work[0] == 11) {
                        for (i = 0; i < 12; i++) {
                            other = &stackedDeck_cards[i];
                            otherObj = other->obj;
                            if (other->spot == 6 && (other->cardStep != 4 || otherObj->trans.x != stackedDeck_cardSpots[5].x)) {
                                busy = 1;
                            }
                        }
                        if (!busy) {
                            for (i = 0; i < 12; i++) {
                                other = &stackedDeck_cards[i];
                                other->cardStep = 7;
                                stackedDeck_cardSfxState = 0;
                            }
                        }
                    }
                    break;
                case 7:
                    spot = (u8)(rand8() % 12);
                    if (card->spot == 5) {
                        while (TRUE) {
                            if ((spot == 0 || spot == 1 || spot == 4 || spot == 5 || spot == 8 || spot == 9) && stackedDeck_spotTaken[spot] == 0) {
                                card->spot = spot;
                                stackedDeck_spotTaken[spot] = 1;
                                card->cardStep = 8;
                                break;
                            }
                            spot++;
                            if (spot >= 12) {
                                spot = 0;
                            }
                        }
                    } else {
                        while (TRUE) {
                            if ((spot == 2 || spot == 3 || spot == 6 || spot == 7 || spot == 10 || spot == 11) && stackedDeck_spotTaken[spot] == 0) {
                                card->spot = spot;
                                stackedDeck_spotTaken[spot] = 1;
                                card->cardStep = 8;
                                break;
                            }
                            spot++;
                            if (spot >= 12) {
                                spot = 0;
                            }
                        }
                    }
                    break;
                case 8:
                    if (obj->work[0] == 11 && stackedDeck_cardSfxState == 0) {
                        stackedDeck_cardSfxState = 1;
                        HuAudFXPlay(0x449);
                    }
                    if (stackedDeck_cardSpots[card->spot].x < obj->trans.x) {
                        obj->trans.x -= 40.0f;
                    } else if (obj->trans.x < stackedDeck_cardSpots[card->spot].x) {
                        obj->trans.x += 40.0f;
                    }
                    if (stackedDeck_cardSpots[card->spot].x - 30.0f < obj->trans.x && obj->trans.x < stackedDeck_cardSpots[card->spot].x + 30.0f) {
                        obj->trans.x = stackedDeck_cardSpots[card->spot].x;
                    }
                    if (stackedDeck_cardSpots[card->spot].z < obj->trans.z) {
                        obj->trans.z -= 40.0f;
                    } else if (obj->trans.z < stackedDeck_cardSpots[card->spot].z) {
                        obj->trans.z += 40.0f;
                    }
                    if (stackedDeck_cardSpots[card->spot].z - 30.0f < obj->trans.z && obj->trans.z < stackedDeck_cardSpots[card->spot].z + 30.0f) {
                        obj->trans.z = stackedDeck_cardSpots[card->spot].z;
                    }
                    if (obj->trans.x == stackedDeck_cardSpots[card->spot].x && obj->trans.z == stackedDeck_cardSpots[card->spot].z) {
                        if (obj->trans.y > 0.0f) {
                            obj->trans.y -= 5.0f;
                        }
                        if (obj->trans.y < 0.0f) {
                            obj->trans.y = 0.0f;
                        }
                    }
                    busy = 0;
                    if (obj->work[0] == 11) {
                        for (i = 0; i < 12; i++) {
                            other = &stackedDeck_cards[i];
                            otherObj = other->obj;
                            if (other->cardStep != 8 || otherObj->trans.x != stackedDeck_cardSpots[other->spot].x || otherObj->trans.z != stackedDeck_cardSpots[other->spot].z || otherObj->trans.y != 0.0f) {
                                busy = 1;
                            }
                        }
                        if (!busy) {
                            for (i = 0; i < 12; i++) {
                                other = &stackedDeck_cards[i];
                                other->cardStep = 0;
                            }
                            stackedDeck_finishedPhase = 3;
                        }
                    }
                    break;
            }
            break;
        case 7:
            if (stackedDeck_flippedType == 4 && card->inPlay == 1) {
                if (card->flipped == 0 && obj->work[1] == 3) {
                    card->flipped = 1;
                    stackedDeck_flippedType = 3;
                }
            } else if (*(s32 *)&card->flipped == 0x10001) {
                if (card->velY > 0.0f) {
                    card->shadowScaleZ -= 0.02;
                } else if (card->velY < 0.0f) {
                    card->shadowScaleZ += 0.02;
                }
                obj->trans.y = stackedDeck_ApplyVelocity(obj->trans.y, &card->velY, 1.0f);
                card->flipAngle += 45.0f;
                if (card->flipAngle > 900.0f) {
                    card->flipAngle = 900.0f;
                }
                if (card->velY > 0.0f) {
                    card->shadowScaleX -= 0.05f;
                    card->shadowAlpha -= 3;
                } else if (card->velY < 0.0f) {
                    card->shadowScaleX += 0.05f;
                    card->shadowAlpha += 3;
                }
                if (obj->trans.y <= 0.0f) {
                    obj->trans.y = 0.0f;
                    Hu3DModelAttrChange(obj->model[1], 4, 4);
                    card->shadowScaleZ = 1.0f;
                    switch (obj->work[1]) {
                        case 1:
                            stackedDeck_SetCardFace(obj, 3);
                            break;
                        case 2:
                            stackedDeck_SetCardFace(obj, 4);
                            break;
                        case 3:
                            stackedDeck_SetCardFace(obj, 5);
                            break;
                    }
                    card->landedFrames++;
                    if (card->landedFrames >= 7) {
                        card->landedFrames = 0;
                        stackedDeck_finishedPhase = 7;
                    }
                }
            }
            break;
        case 8:
        case 9:
        case 11:
        case 12:
        case 14:
        case 15:
        case 16:
        case 17:
            if (card->flipped == 1) {
                card->scale -= 0.02f;
                card->shadowScaleX -= 0.02f;
                card->shadowScaleZ -= 0.02f;
                card->backAlpha -= 15;
                if (card->scale < 0.1f) {
                    card->scale = 0.1f;
                    Hu3DModelAttrChange(obj->model[0], 4, 4);
                    Hu3DModelAttrChange(obj->model[2], 4, 4);
                    card->flipped = 0;
                    card->inPlay = 0;
                    stackedDeck_spotTaken[card->spot] = 0;
                    card->spot = 0;
                    card->velY = 15.0f;
                    card->flipAngle = 0.0f;
                    card->shadowAlpha = 150;
                    card->backAlpha = 0;
                    card->scale = 1.0f;
                    card->shadowScaleX = 1.0f;
                    card->shadowScaleZ = 1.0f;
                }
            }
            break;
    }
    if (card->shadowAlpha < 0) {
        card->shadowAlpha = 0;
    }
    if (card->shadowAlpha > 150) {
        card->shadowAlpha = 150;
    }
    Hu3DModelTPLvlSet(obj->model[1], card->shadowAlpha);
    if (card->backAlpha < 0) {
        card->backAlpha = 0;
    }
    if (card->backAlpha > 255) {
        card->backAlpha = 255;
    }
    Hu3DModelTPLvlSet(obj->model[2], card->backAlpha);
    obj->rot.x = 0.0f;
    obj->rot.y = 180.0f;
    obj->rot.z = stackedDeck_AddAngle(card->flipAngle, 0.0f);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(obj->model[2], obj->rot.x, obj->rot.y, obj->rot.z);
    obj->scale.x = card->scale;
    obj->scale.y = card->scale;
    obj->scale.z = card->scale;
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    if (card->shadowScaleX < 0.1f) {
        card->shadowScaleX = 0.1f;
    }
    if (card->shadowScaleX > 1.0f) {
        card->shadowScaleX = 1.0f;
    }
    Hu3DModelScaleSet(obj->model[1], card->shadowScaleX, obj->scale.y, card->shadowScaleZ);
    Hu3DModelScaleSet(obj->model[2], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    card->shadowOfsX = 10.0f;
    if (obj->trans.z < -100.0f) {
        card->shadowOfsZ = 40.0f;
    } else if (obj->trans.z < 400.0f) {
        card->shadowOfsZ = 35.0f;
    } else {
        card->shadowOfsZ = 30.0f;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x + card->shadowOfsX, -4.0f, obj->trans.z + card->shadowOfsZ);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
}

// Load a card, its shadow and its back.
void stackedDeck_InitCard(omObjData *obj) {
    StackedDeckCard *card = &stackedDeck_cards[obj->work[0]];

    obj->model[0] = ModelRead3(0x4B0008, 0x2A9);
    obj->model[1] = ModelRead3(0x4B0009, 0x2A9);
    obj->model[2] = ModelRead3(0x4B000B, 0x2A9);
    if (obj->work[0] == 0) {
        stackedDeck_faceAnimData[0] = DataRead(0x4B0002);
        stackedDeck_faceAnimData[1] = DataRead(0x4B0003);
        stackedDeck_faceAnimData[2] = DataRead(0x4B0004);
        stackedDeck_faceAnimData[3] = DataRead(0x4B0005);
        stackedDeck_faceAnimData[4] = DataRead(0x4B0006);
        stackedDeck_faceAnimData[5] = DataRead(0x4B0007);
    }
    stackedDeck_cardFaceAnims[obj->work[0]] = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, stackedDeck_faceAnimData[0], 0, stackedDeck_cardFaceMaterial);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    card->shadowAlpha = 150;
    Hu3DModelColorChangeInit(obj->model[1]);
    Hu3DModelTPLvlSet(obj->model[1], card->shadowAlpha);
    card->backAlpha = 0;
    Hu3DModelColorChangeInit(obj->model[2]);
    Hu3DModelTPLvlSet(obj->model[2], card->backAlpha);
    card->velY = 15.0f;
    card->flipAngle = 0.0f;
    obj->rot.x = 0.0f;
    obj->rot.y = 180.0f;
    obj->rot.z = stackedDeck_AddAngle(card->flipAngle, 0.0f);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelRotSet(obj->model[2], obj->rot.x, obj->rot.y, obj->rot.z);
    card->scale = 1.0f;
    card->shadowScaleX = 1.0f;
    card->shadowScaleZ = 1.0f;
    obj->scale.x = card->scale;
    obj->scale.y = card->scale;
    obj->scale.z = card->scale;
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[1], card->shadowScaleX, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[2], obj->scale.x, obj->scale.y, obj->scale.z);
    obj->trans.x = stackedDeck_cardSpots[obj->work[0]].x;
    obj->trans.y = 0.0f;
    obj->trans.z = stackedDeck_cardSpots[obj->work[0]].z;
    card->shadowOfsX = 0.0f;
    card->shadowOfsZ = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x + card->shadowOfsX, -4.0f, obj->trans.z + card->shadowOfsZ);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->func = stackedDeck_UpdateCard;
}

void stackedDeck_InitCard(omObjData *obj);

// Create the 12 cards.
void stackedDeck_CreateCards(void) {
    s16 i;
    StackedDeckCard *slot;
    omObjData *obj;

    for (i = 0; i < 12; i++) {
        slot = &stackedDeck_cards[i];
        obj = omAddObj(550, 3, 3, -1, stackedDeck_InitCard);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

// Act out Toad, Boo or Baby Bowser after their card is flipped.
void stackedDeck_UpdateCharacter(omObjData *obj) {
    StackedDeckCharacter *character;
    omObjData *player;
    omObjData *cardObj;
    StackedDeckPlayer *slot;
    StackedDeckCard *card;
    s16 i;

    character = &stackedDeck_characters[obj->work[0]];
    for (i = 0; i < 4; i++) {
        slot = &stackedDeck_players[i];
        player = slot->obj;
        if (player->work[1] == 0) {
            break;
        }
    }
    switch (stackedDeck_phase) {
        case 8:
            if (obj->work[0] != 0) {
                break;
            }
            switch (character->charState) {
                case 0:
                    for (i = 0; i < 12; i++) {
                        card = &stackedDeck_cards[i];
                        cardObj = card->obj;
                        if (card->flipped == 1) {
                            character->charState = 1;
                            obj->trans.x = cardObj->trans.x;
                            obj->trans.y = 0.0f;
                            obj->trans.z = cardObj->trans.z;
                            character->angle = 0.0f;
                            break;
                        }
                    }
                    break;
                case 1:
                    character->angle += 30.0f;
                    stackedDeck_SetCharacterMotion(obj, 0, 0, 5, 2, &character->charMotion);
                    if (stackedDeck_poofState == 0) {
                        stackedDeck_poofState = 1;
                        HuAudFXPlay(0x446);
                    }
                    Hu3DModelAttrChange(obj->model[0], 4, 0);
                    Hu3DModelAttrChange(obj->model[1], 4, 0);
                    character->velY = 20.0f;
                    character->shadowScale = 1.0f;
                    character->charState = 2;
                    HuAudFXPlay(0x44C);
                    if (!(GwPlayer[player->work[0]].stat & 1)) {
                        omVibrate(player->work[0], 2, 3, 10);
                    }
                    break;
                case 2:
                    if (character->velY > 0.0f) {
                        character->shadowScale -= 0.03;
                    } else if (character->velY < 0.0f) {
                        character->shadowScale += 0.03;
                    }
                    character->angle += 30.0f;
                    obj->trans.y = stackedDeck_ApplyVelocity(obj->trans.y, &character->velY, 1.0f);
                    if (obj->trans.y < 0.0f) {
                        obj->trans.y = 0.0f;
                        character->shadowScale = 1.0f;
                        character->charState = 3;
                    }
                    break;
                case 3:
                    character->charState = 4;
                    break;
                case 4:
                    stackedDeck_SetCharacterMotion(obj, 1, 0, 5, 2, &character->charMotion);
                    if (obj->trans.z < 150.0f) {
                        obj->trans.z += 25.0f;
                        character->angle = 0.0f;
                    } else {
                        if (character->exitDir == 0) {
                            character->exitDir = !(obj->trans.x <= player->trans.x) ? 2 : 1;
                        }
                        if (character->exitDir == 1) {
                            obj->trans.x -= 25.0f;
                            character->angle = 270.0f;
                        } else if (character->exitDir == 2) {
                            obj->trans.x += 25.0f;
                            character->angle = 90.0f;
                        }
                    }
                    if (obj->trans.x < -1000.0f || obj->trans.x > 1000.0f) {
                        character->exitDir = 0;
                        Hu3DModelAttrChange(obj->model[0], 4, 4);
                        Hu3DModelAttrChange(obj->model[1], 4, 4);
                        character->charState = 5;
                    }
                    break;
                case 5:
                    break;
            }
            break;
        case 9:
            if (obj->work[0] != 1) {
                break;
            }
            switch (character->charState) {
                case 0:
                    for (i = 0; i < 12; i++) {
                        card = &stackedDeck_cards[i];
                        cardObj = card->obj;
                        if (card->flipped == 1) {
                            character->charState = 1;
                            obj->trans.x = cardObj->trans.x;
                            obj->trans.y = 0.0f;
                            obj->trans.z = cardObj->trans.z;
                            character->angle = 0.0f;
                            character->charScale = 0.1f;
                            character->alpha = 0;
                            break;
                        }
                    }
                    break;
                case 1:
                    character->angle += 30.0f;
                    character->charScale += 0.05f;
                    if (character->charScale >= 1.7f) {
                        character->charScale = 1.7f;
                    }
                    character->alpha += 10;
                    if (character->alpha >= 0x100) {
                        character->alpha = 0xFF;
                    }
                    stackedDeck_SetCharacterMotion(obj, 0, 0, 5, 2, &character->charMotion);
                    if (stackedDeck_poofState == 0) {
                        stackedDeck_poofState = 1;
                        HuAudFXPlay(0x446);
                    }
                    Hu3DModelAttrChange(obj->model[0], 4, 0);
                    Hu3DModelAttrChange(obj->model[1], 4, 0);
                    character->velY = 20.0f;
                    character->shadowScale = character->charScale;
                    character->charState = 2;
                    HuAudFXPlay(0x44D);
                    character->sfxTimer = 0;
                    if (!(GwPlayer[player->work[0]].stat & 1)) {
                        omVibrate(player->work[0], 10, 0, 10);
                    }
                    break;
                case 2:
                    character->shadowScale = character->charScale;
                    character->angle += 30.0f;
                    character->charScale += 0.05f;
                    if (character->charScale >= 1.7f) {
                        character->charScale = 1.7f;
                    }
                    character->alpha += 10;
                    if (character->alpha >= 0x100) {
                        character->alpha = 0xFF;
                    }
                    obj->trans.y = stackedDeck_ApplyVelocity(obj->trans.y, &character->velY, 1.0f);
                    if (obj->trans.y < 0.0f) {
                        obj->trans.y = 0.0f;
                        character->shadowScale = character->charScale;
                        character->charState = 3;
                    }
                    goto sfx;
                case 3:
                    if (character->charTimer < 15) {
                        character->alpha -= 15;
                    } else {
                        character->alpha += 15;
                    }
                    if (character->alpha >= 0x100) {
                        character->alpha = 0xFF;
                    } else if (character->alpha < 0) {
                        character->alpha = 0;
                    }
                    character->charTimer++;
                    if (character->charTimer >= 31) {
                        character->charState = 4;
                        character->charTimer = 0;
                        character->alpha = 0xFF;
                    }
                    goto sfx;
                case 4:
                    if (player->trans.z < 1500.0f) {
                        character->angle = atan2df(player->trans.x - obj->trans.x, player->trans.z - obj->trans.z);
                        stackedDeck_CalcStepToward(player->trans.x, player->trans.z, obj->trans.x, obj->trans.z, &character->velX, &character->velZ, 15.0f);
                    } else {
                        character->angle = atan2df(player->trans.x - obj->trans.x, 2500.0f - obj->trans.z);
                        stackedDeck_CalcStepToward(player->trans.x, 2500.0f, obj->trans.x, obj->trans.z, &character->velX, &character->velZ, 17.0f);
                    }
                    obj->trans.x += character->velX;
                    obj->trans.z += character->velZ;
                    if (obj->trans.x < -2000.0f || obj->trans.x > 2000.0f || obj->trans.z > 2000.0f) {
                        Hu3DModelAttrChange(obj->model[0], 4, 4);
                        Hu3DModelAttrChange(obj->model[1], 4, 4);
                        character->charState = 5;
                        character->velX = 0.0f;
                        character->velZ = 0.0f;
                        character->charScale = 1.7f;
                        character->alpha = 0;
                    }
                sfx:
                    character->sfxTimer++;
                    if (character->sfxTimer >= 45) {
                        character->sfxTimer = 0;
                        HuAudFXPlay(0x44D);
                    }
                    break;
                case 5:
                    break;
            }
            obj->scale.x = obj->scale.y = obj->scale.z = character->charScale;
            Hu3DModelTPLvlSet(obj->model[0], character->alpha);
            Hu3DModelTPLvlSet(obj->model[1], character->alpha);
            break;
        case 11:
        case 14:
        case 15:
        case 16:
        case 17:
            if (obj->work[0] != 2) {
                break;
            }
            switch (character->charState) {
                case 0:
                    for (i = 0; i < 12; i++) {
                        card = &stackedDeck_cards[i];
                        cardObj = card->obj;
                        if (card->flipped == 1) {
                            character->charState = 1;
                            obj->trans.x = cardObj->trans.x;
                            obj->trans.y = 0.0f;
                            obj->trans.z = cardObj->trans.z;
                            character->angle = 0.0f;
                            break;
                        }
                    }
                    break;
                case 1:
                    character->angle += 30.0f;
                    stackedDeck_SetCharacterMotion(obj, 0, 0, 5, 2, &character->charMotion);
                    if (stackedDeck_poofState == 0) {
                        stackedDeck_poofState = 1;
                        HuAudFXPlay(0x446);
                    }
                    Hu3DModelAttrChange(obj->model[0], 4, 0);
                    Hu3DModelAttrChange(obj->model[1], 4, 0);
                    character->velY = 20.0f;
                    character->shadowScale = 1.0f;
                    character->charState = 2;
                    HuAudFXPlay(0x44B);
                    break;
                case 2:
                    if (character->velY > 0.0f) {
                        character->shadowScale -= 0.03;
                    } else if (character->velY < 0.0f) {
                        character->shadowScale += 0.03;
                    }
                    character->angle += 30.0f;
                    obj->trans.y = stackedDeck_ApplyVelocity(obj->trans.y, &character->velY, 1.0f);
                    if (obj->trans.y < 0.0f) {
                        obj->trans.y = 0.0f;
                        character->shadowScale = 1.0f;
                        character->charState = 3;
                    }
                    break;
                case 3:
                    Hu3DMotionSpeedSet(obj->model[0], 2.0f);
                    character->charState = 4;
                    break;
                case 4:
                    stackedDeck_SetCharacterMotion(obj, 1, 0, 5, 2, &character->charMotion);
                    character->angle = atan2df(player->trans.x - obj->trans.x, player->trans.z - obj->trans.z);
                    stackedDeck_CalcStepToward(player->trans.x, player->trans.z, obj->trans.x, obj->trans.z, &character->velX, &character->velZ, 30.0f);
                    obj->trans.x += character->velX;
                    obj->trans.z += character->velZ;
                    if (obj->trans.x < player->trans.x + 120.0f && player->trans.x - 120.0f < obj->trans.x && obj->trans.z < player->trans.z + 120.0f && player->trans.z - 120.0f < obj->trans.z) {
                        character->charState = 5;
                    }
                    break;
                case 5:
                    if (character->exitDir == 0) {
                        character->exitDir = !(obj->trans.x <= 0.0f) ? 2 : 1;
                    }
                    stackedDeck_SetCharacterMotion(obj, 0, 0, 5, 2, &character->charMotion);
                    character->charTimer++;
                    if (character->charTimer >= 16) {
                        character->charState = 6;
                        character->charTimer = 0;
                    }
                    break;
                case 6:
                    stackedDeck_SetCharacterMotion(obj, 1, 0, 5, 2, &character->charMotion);
                    if (obj->trans.z < 150.0f) {
                        obj->trans.z += 30.0f;
                        character->angle = 0.0f;
                    } else if (character->exitDir == 1) {
                        obj->trans.x -= 25.0f;
                        character->angle = 270.0f;
                    } else if (character->exitDir == 2) {
                        obj->trans.x += 25.0f;
                        character->angle = 90.0f;
                    }
                    if (obj->trans.x < -1000.0f || obj->trans.x > 1000.0f) {
                        character->exitDir = 0;
                        Hu3DModelAttrChange(obj->model[0], 4, 4);
                        Hu3DModelAttrChange(obj->model[1], 4, 4);
                        Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                        character->velX = 0.0f;
                        character->velZ = 0.0f;
                        character->charState = 7;
                    }
                    break;
                case 7:
                    break;
            }
            break;
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 1.5f, obj->trans.z);
    if (character->angle > 720.0f) {
        character->angle = 720.0f;
    }
    obj->rot.y = stackedDeck_AddAngle(character->angle, 0.0f);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[1], character->shadowScale, obj->scale.y, character->shadowScale);
}

// Load Toad, Boo or Baby Bowser and a shadow, hidden.
void stackedDeck_InitCharacter(omObjData *obj) {
    StackedDeckCharacter *character = &stackedDeck_characters[obj->work[0]];

    switch (obj->work[0]) {
        case 0:
            obj->model[0] = ModelRead3(0xA0000, 0x2B9);
            MotionRead(obj, 0, 0xA0001);
            MotionRead(obj, 1, 0xA0006);
            Hu3DMotionCopy(obj->model[0], obj->motion[0]);
            Hu3DMotionAttrChange(obj->model[0], 2, 2);
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            obj->trans.x = 0.0f;
            obj->trans.y = 0.0f;
            obj->trans.z = 0.0f;
            obj->scale.x = 1.0f;
            obj->scale.y = 1.0f;
            obj->scale.z = 1.0f;
            obj->rot.x = 0.0f;
            obj->rot.y = 0.0f;
            obj->rot.z = 0.0f;
            break;
        case 1:
            obj->model[0] = ModelRead3(0xA00C4, 0x2A9);
            MotionRead(obj, 0, 0xA00C7);
            Hu3DMotionCopy(obj->model[0], obj->motion[0]);
            Hu3DMotionAttrChange(obj->model[0], 2, 2);
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            obj->trans.x = 0.0f;
            obj->trans.y = 50.0f;
            obj->trans.z = 0.0f;
            obj->scale.x = 1.7f;
            obj->scale.y = 1.7f;
            obj->scale.z = 1.7f;
            obj->rot.x = 0.0f;
            obj->rot.y = 0.0f;
            obj->rot.z = 0.0f;
            character->alpha = 0;
            Hu3DModelColorChangeInit(obj->model[0]);
            Hu3DModelTPLvlSet(obj->model[0], character->alpha);
            break;
        case 2:
            obj->model[0] = ModelRead3(0xA00EE, 0x2B9);
            MotionRead(obj, 0, 0xA00EF);
            MotionRead(obj, 1, 0xA0103);
            Hu3DMotionCopy(obj->model[0], obj->motion[0]);
            Hu3DMotionAttrChange(obj->model[0], 2, 2);
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            obj->trans.x = 0.0f;
            obj->trans.y = 0.0f;
            obj->trans.z = 0.0f;
            obj->scale.x = 1.0f;
            obj->scale.y = 1.0f;
            obj->scale.z = 1.0f;
            obj->rot.x = 0.0f;
            obj->rot.y = 0.0f;
            obj->rot.z = 0.0f;
            break;
    }
    obj->model[1] = ModelRead(0, 0xC9);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    if (obj->work[0] == 1) {
        Hu3DModelColorChangeInit(obj->model[1]);
        Hu3DModelTPLvlSet(obj->model[1], character->alpha);
    } else {
        Hu3DModelRemakeStatic(obj->model[1]);
        Hu3DModelDynamicFree(obj->model[1]);
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 1.5f, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    character->shadowScale = 1.0f;
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[1], character->shadowScale, obj->scale.y, character->shadowScale);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    obj->func = stackedDeck_UpdateCharacter;
}

void stackedDeck_InitCharacter(omObjData *obj);

// Create the Toad, Boo and Baby Bowser objects.
void stackedDeck_CreateCharacters(void) {
    s16 i;
    StackedDeckCharacter *slot;
    omObjData *obj;

    for (i = 0; i < 3; i++) {
        slot = &stackedDeck_characters[i];
        obj = omAddObj(570, 5, 5, -1, stackedDeck_InitCharacter);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

void HmfSprFrameSet(s16, u16);
typedef struct StackedDeckShine {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s16 sprite;
    /* 0x06 */ char unk06[0x12];
    /* 0x18 */ f32 frame;
} StackedDeckShine;
extern StackedDeckShine stackedDeck_poofSprite;
u16 HmfSprFrameGet(s16);

// Play the effect on the flipped card when a character comes out.
void stackedDeck_UpdatePoofEffect(omObjData *obj) {
    StackedDeckShine *poof = &stackedDeck_poofSprite;
    StackedDeckCard *card;
    omObjData *cardObj;
    s16 i;

    switch (stackedDeck_poofState) {
        case 0:
            break;
        case 1:
            for (i = 0; i < 12; i++) {
                card = &stackedDeck_cards[i];
                cardObj = card->obj;
                if (card->flipped == 1) {
                    break;
                }
            }
            obj->trans.x = cardObj->trans.x;
            obj->trans.y = -50.0f;
            obj->trans.z = cardObj->trans.z + 150.0f;
            Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
            stackedDeck_poofState = 2;
            break;
        case 2:
            poof->frame += 0.7f;
            HmfSprFrameSet(poof->sprite, (s32)poof->frame);
            if (HmfSprFrameGet(poof->sprite) >= 14) {
                stackedDeck_poofState = 0;
                poof->frame = 0.0f;
            }
            break;
    }
}

typedef struct StackedSpr24 {
    /* 0x00 */ s16 model;
    /* 0x02 */ char unk02[0x22];
} StackedSpr24;
extern StackedSpr24 *D_800CBB60_main;
void HmfSprAttrChange(s16, s32, s32);
void HmfSprAlphaSet(s16, s32);
void HmfSprColorSet(s16, s32, s32, s32);
extern s16 stackedDeck_poofSpriteModel;

// Load the sprite model for that effect.
void stackedDeck_InitPoofEffect(omObjData *obj) {
    void *data;
    s32 spr;

    data = DataRead(0xB);
    spr = HmfSprModelCreate(data, 0x2A0, 8);
    DataClose(data);
    obj->model[0] = D_800CBB60_main[(u16)spr].model;
    stackedDeck_poofSpriteModel = spr;
    HmfSprAttrChange(spr, 1, 1);
    HmfSprColorSet(stackedDeck_poofSpriteModel, 200, 200, 200);
    HmfSprAlphaSet(stackedDeck_poofSpriteModel, 0xFF);
    HmfSprFrameSet(stackedDeck_poofSpriteModel, 0xE);
    obj->scale.x = obj->scale.y = obj->scale.z = 10.0f;
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    obj->func = stackedDeck_UpdatePoofEffect;
}

// Create the effect object.
void stackedDeck_CreatePoofEffect(void) {
    omAddObj(580, 1, 0, -1, stackedDeck_InitPoofEffect)->work[0] = 0;
}

typedef struct StackedDeckAnim {
    /* 0x00 */ char unk00[6];
    /* 0x06 */ s16 count;
} StackedDeckAnim;
extern StackedDeckAnim stackedDeck_hitEffectFrames;

// Play the hit effect on the player that Baby Bowser knocks away.
void stackedDeck_UpdateHitEffect(omObjData *obj) {
    StackedDeckAnim *anim = &stackedDeck_hitEffectFrames;
    omObjData *target;
    s16 i;

    for (i = 0; i < 4; i++) {
        target = (&stackedDeck_players[i])->obj;
        if (target->work[1] == 0) {
            break;
        }
    }
    switch (stackedDeck_hitEffectState) {
        case 0:
            break;
        case 1:
            obj->trans.x = target->trans.x;
            obj->trans.y = 60.0f;
            obj->trans.z = target->trans.z + 60.0f;
            Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
            stackedDeck_hitEffectState = 2;
            if (!(GwPlayer[target->work[0]].stat & 1)) {
                omVibrate(target->work[0], 20, 0, 20);
            }
            break;
        case 2:
            if (anim->count < 5) {
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                anim->count++;
            } else {
                stackedDeck_hitEffectState = 0;
                anim->count = 0;
                Hu3DModelAttrChange(obj->model[0], 4, 4);
            }
            break;
    }
}

extern s16 stackedDeck_hitSpriteModel;
void stackedDeck_UpdateHitEffect(omObjData *);

// Load the hit effect sprite model, hidden.
void stackedDeck_InitHitEffect(omObjData *obj) {
    void *data;
    s32 spr;

    data = DataRead(0x4B0001);
    spr = HmfSprModelCreate(data, 0x2A0, 8);
    DataClose(data);
    obj->model[0] = D_800CBB60_main[(u16)spr].model;
    stackedDeck_hitSpriteModel = spr;
    HmfSprAttrChange(spr, 2, 0);
    HmfSprFrameSet(stackedDeck_hitSpriteModel, 0);
    Hu3DMotionSpeedSet(obj->model[0], 3.0f);
    obj->scale.x = obj->scale.y = obj->scale.z = 5.0f;
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    obj->func = stackedDeck_UpdateHitEffect;
}

// Create the hit effect object.
void stackedDeck_CreateHitEffect(void) {
    omAddObj(590, 1, 0, -1, stackedDeck_InitHitEffect)->work[0] = 0;
}

extern StackedDeckWork stackedDeck_signs[];
extern f32 stackedDeck_signSpeeds[];

// Swing one question mark sign, faster for Toad and Boo, spinning during the shuffles and
// Baby Bowser's attack.
void stackedDeck_UpdateQuestionSign(omObjData *obj) {
    StackedDeckWork *sign = &stackedDeck_signs[obj->work[0]];
    StackedDeckWork *other;
    f32 speed;
    s16 moving;
    s16 i;

    switch (stackedDeck_phase) {
        case 8:
            speed = 2.0f;
            break;
        case 9:
            speed = 4.0f;
            break;
        default:
            speed = 1.0f;
            break;
    }
    switch (stackedDeck_phase) {
        case 2:
            sign->angle = sign->angle - stackedDeck_signSpeeds[obj->work[0]] * 5.0f;
            if (sign->angle < 0.0f) {
                sign->angle = stackedDeck_AddAngle(sign->angle, 0.0f);
            }
            sign->swingDir = 0;
            break;
        case 3:
            sign->angle = stackedDeck_signSpeeds[obj->work[0]] * 5.0f + sign->angle;
            if (sign->angle > 360.0f) {
                sign->angle = stackedDeck_AddAngle(sign->angle, 0.0f);
            }
            sign->swingDir = 0;
            break;
        case 11:
            if (obj->work[0] == 0 || obj->work[0] == 2) {
                sign->angle = stackedDeck_signSpeeds[obj->work[0]] * 5.0f + sign->angle;
            } else {
                sign->angle = sign->angle - stackedDeck_signSpeeds[obj->work[0]] * 5.0f;
            }
            if (sign->angle > 360.0f) {
                sign->angle = stackedDeck_AddAngle(sign->angle, 0.0f);
            }
            if (sign->angle < 0.0f) {
                sign->angle = stackedDeck_AddAngle(sign->angle, 0.0f);
            }
            sign->swingDir = 0;
            break;
        default:
            switch (sign->swingDir) {
                case 0:
                    if (sign->angle > -40.0f) {
                        sign->angle = sign->angle - speed * stackedDeck_signSpeeds[obj->work[0]];
                    } else {
                        sign->angle = -40.0f;
                    }
                    moving = 0;
                    for (i = 0; i < 3; i++) {
                        other = &stackedDeck_signs[i];
                        if (other->angle != -40.0f) {
                            moving = 1;
                        }
                    }
                    if (moving == 0) {
                        for (i = 0; i < 3; i++) {
                            other = &stackedDeck_signs[i];
                            other->swingDir = 1;
                        }
                    }
                    break;
                case 1:
                    if (sign->angle < 40.0f) {
                        sign->angle = speed * stackedDeck_signSpeeds[obj->work[0]] + sign->angle;
                    } else {
                        sign->angle = 40.0f;
                    }
                    moving = 0;
                    for (i = 0; i < 3; i++) {
                        other = &stackedDeck_signs[i];
                        if (other->angle != 40.0f) {
                            moving = 1;
                        }
                    }
                    if (moving == 0) {
                        for (i = 0; i < 3; i++) {
                            other = &stackedDeck_signs[i];
                            other->swingDir = 0;
                        }
                    }
                    break;
            }
            break;
    }
    obj->rot.z = stackedDeck_AddAngle(sign->angle, 0.0f);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
}

extern Vec2f stackedDeck_signPositions[];
extern s32 stackedDeck_signModel;
extern StackedDeckWork stackedDeck_signs[];
void stackedDeck_UpdateQuestionSign(omObjData *);

// Load one question mark sign.
void stackedDeck_InitQuestionSign(omObjData *obj) {
    StackedDeckWork *sign = &stackedDeck_signs[obj->work[0]];

    if (obj->work[0] == 0) {
        obj->model[0] = ModelRead3(0x4B000A, 0x2B9);
        stackedDeck_signModel = obj->model[0];
    } else {
        obj->model[0] = Hu3DModelLink(stackedDeck_signModel);
    }
    obj->trans.x = stackedDeck_signPositions[obj->work[0]].x * 5.0f;
    obj->trans.y = stackedDeck_signPositions[obj->work[0]].y * 5.0f;
    obj->trans.z = -875.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->rot.x = 0.0f;
    obj->rot.y = 180.0f;
    obj->rot.z = 0.0f;
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    obj->scale.x = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.z = 1.0f;
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    sign->angle = 0;
    Hu3DModelAttrChange(obj->model[0], 4, 0);
    obj->func = stackedDeck_UpdateQuestionSign;
}

extern StackedDeckWork stackedDeck_signs[];
void stackedDeck_InitQuestionSign(omObjData *obj);

// Create the three question mark signs.
void stackedDeck_CreateQuestionSigns(void) {
    s16 i;
    StackedDeckWork *slot;
    omObjData *obj;

    for (i = 0; i < 3; i++) {
        slot = &stackedDeck_signs[i];
        obj = omAddObj(600, 1, 1, -1, stackedDeck_InitQuestionSign);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

extern s32 stackedDeck_cameraSet;

// Set the camera, once.
void stackedDeck_InitCamera(void) {
    u32 i;

    if (stackedDeck_cameraSet == 0) {
        stackedDeck_cameraSet = 1;
        for (i = 0; i < 1; i++) {
            CZoomM[i] = 2522.7217f;
            CRotM[i].x = 332.3684f;
            CRotM[i].y = 0.0f;
            CRotM[i].z = 0.0f;
            CenterM[i].x = 0.0f;
            CenterM[i].y = -200.0f;
            CenterM[i].z = 75.0f;
        }
    }
}

extern void *stackedDeck_faceAnimData[];
extern s16 stackedDeck_cardFaceAnims[];

// Free the card pictures and leave the minigame.
void stackedDeck_ExitOverlay(omObjData *obj) {
    s16 i;

    for (i = 0; i < 6; i++) {
        DataClose(stackedDeck_faceAnimData[i]);
    }
    for (i = 0; i < 12; i++) {
        HmfAnimKill(stackedDeck_cardFaceAnims[i]);
    }
    osViBlack(0);
    omOvlReturnEx(1);
}

// Wait for the wipe to finish.
void stackedDeck_WaitExitWipeOut(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = stackedDeck_ExitOverlay;
    }
}

// When practice is quit, start the wipe out.
void stackedDeck_CheckExitRequest(omObjData *obj) {
    if (D_800D530C_main == 1) {
        WipeCreateOut(0, 20);
        obj->func = stackedDeck_WaitExitWipeOut;
        HuAudSeqFadeOut(30);
        HuAudFXFadeOutAll(30);
    }
}

// Move the game from one phase to the next.
void stackedDeck_UpdateGame(omObjData *obj) {
    StackedDeckPlayer *slots[4];
    omObjData *players[4];
    s16 i;

    for (i = 0; i < 4; i++) {
        slots[i] = &stackedDeck_players[i];
        players[i] = slots[i]->obj;
    }
    switch (stackedDeck_phase) {
        case 0:
            stackedDeck_SetPhase(1);
            stackedDeck_phaseTimer = 0;
            break;
        case 1:
            if (stackedDeck_finishedPhase == 1) {
                if (!(rand8() & 1)) {
                    stackedDeck_SetPhase(2);
                } else {
                    stackedDeck_SetPhase(3);
                }
            }
            break;
        case 2:
            if (stackedDeck_finishedPhase == 2) {
                if (stackedDeck_shuffleCount == 0) {
                    stackedDeck_SetPhase(4);
                } else {
                    stackedDeck_SetPhase(0xD);
                }
                if (++stackedDeck_shuffleCount > 4) {
                    stackedDeck_shuffleCount = 4;
                }
            }
            break;
        case 3:
            if (stackedDeck_finishedPhase == 3) {
                if (stackedDeck_shuffleCount == 0) {
                    stackedDeck_SetPhase(4);
                } else {
                    stackedDeck_SetPhase(0xD);
                }
                if (++stackedDeck_shuffleCount > 4) {
                    stackedDeck_shuffleCount = 4;
                }
            }
            break;
        case 4:
            if (stackedDeck_finishedPhase == 4) {
                stackedDeck_SetPhase(5);
                stackedDeck_phaseTimer = 0;
            }
            break;
        case 5:
            if (stackedDeck_phaseTimer == 0) {
                GMesCreate(7);
                stackedDeck_phaseTimer++;
            } else if (stackedDeck_phaseTimer > 42) {
                HuAudSeqPlay(0x35);
            } else {
                stackedDeck_phaseTimer++;
            }
            if (GMesStatGet() == 0) {
                stackedDeck_SetPhase(6);
                GMesCreate(0x1A, 0xA, 0xA0, 0x1C);
                stackedDeck_phaseTimer = 301;
            }
            break;
        case 13:
            if (stackedDeck_finishedPhase == 0xD) {
                stackedDeck_SetPhase(6);
                GMesCreate(0x1A, 0xA, 0xA0, 0x1C);
                stackedDeck_phaseTimer = 301;
            }
            break;
        case 6:
            if (stackedDeck_phaseTimer > 0) {
                stackedDeck_phaseTimer--;
                GMesTimerValueSet((stackedDeck_phaseTimer + 29) / 30);
            } else if (stackedDeck_finishedPhase != 6 && stackedDeck_pickerAirborne == 0) {
                stackedDeck_flippedType = 4;
                GMesTimerEnd();
                stackedDeck_phaseTimer = 0;
                stackedDeck_SetPhase(7);
            }
            if (stackedDeck_finishedPhase == 6) {
                GMesTimerEnd();
                stackedDeck_phaseTimer = 0;
                stackedDeck_SetPhase(7);
            }
            break;
        case 7:
            if (stackedDeck_finishedPhase == 7) {
                stackedDeck_phaseTimer = 0;
                switch (stackedDeck_flippedType) {
                    case 1:
                        stackedDeck_SetPhase(8);
                        break;
                    case 2:
                        stackedDeck_SetPhase(9);
                        break;
                    case 3:
                        if (stackedDeck_lastInLine == 1) {
                            stackedDeck_SetPhase(0xE);
                        } else {
                            stackedDeck_SetPhase(0xB);
                        }
                        break;
                }
            }
            break;
        case 8:
            if (stackedDeck_finishedPhase == 8) {
                stackedDeck_toadCardCount--;
                stackedDeck_SetPhase(0xD);
            }
            break;
        case 9:
            if (stackedDeck_finishedPhase == 9) {
                stackedDeck_booCardCount--;
                stackedDeck_SetPhase(0xA);
            }
            break;
        case 10:
            if (stackedDeck_finishedPhase == 0xA) {
                stackedDeck_SetPhase(0xD);
            }
            break;
        case 11:
            if (stackedDeck_finishedPhase == 0xB) {
                stackedDeck_bowserCardCount--;
                stackedDeck_SetPhase(0xD);
            }
            break;
        case 14:
            if (stackedDeck_lastHitStarted == 1) {
                GMesCreate(0x12);
                HuAudSeqFadeOut(0x78);
                stackedDeck_SetPhase(0xF);
                stackedDeck_phaseTimer = -15;
            }
            break;
        case 15:
            if (GMesStatGet() == 0) {
                if (stackedDeck_phaseTimer >= 0) {
                    stackedDeck_SetPhase(0x10);
                    stackedDeck_phaseTimer = 98;
                } else {
                    stackedDeck_phaseTimer++;
                }
            }
            break;
        case 16:
            if (stackedDeck_phaseTimer == 98) {
                HuAudSeqPlay(0x65);
            }
            if (stackedDeck_phaseTimer > 0) {
                stackedDeck_phaseTimer--;
            } else {
                stackedDeck_SetPhase(0x11);
                stackedDeck_phaseTimer = 0;
                for (i = 0; i < 4; i++) {
                    GwPlayer[players[i]->work[0]].bonusCoin = slots[i]->place;
                }
            }
            break;
        case 17:
            if (stackedDeck_phaseTimer == 0) {
                WipeCreateOut(0, 0x14);
                obj->func = stackedDeck_WaitExitWipeOut;
                stackedDeck_phaseTimer++;
            }
            break;
    }
}

// Reset the game state, create all the objects and wipe in.
void stackedDeck_InitGame(omObjData *obj) {
    s16 i;
    s16 j;

    MgFlowStateSet(2);
    stackedDeck_phaseTimer = 0;
    stackedDeck_phase = 0;
    stackedDeck_finishedPhase = 0;
    stackedDeck_shuffleCount = 0;
    stackedDeck_toadCardCount = 0;
    stackedDeck_booCardCount = 0;
    stackedDeck_bowserCardCount = 0;
    stackedDeck_poofState = 0;
    stackedDeck_hitEffectState = 0;
    stackedDeck_flippedType = 0;
    stackedDeck_lastInLine = 3;
    for (i = 0; i < 4; i++) {
        stackedDeck_lineSpotTaken[i] = 0;
    }
    stackedDeck_pickerAirborne = 0;
    for (i = 0; i < 12; i++) {
        stackedDeck_spotTaken[i] = 0;
    }
    stackedDeck_dealtCount = 0;
    stackedDeck_topCardMoved = 0;
    stackedDeck_topCard = 0;
    for (i = 0; i < 4; i++) {
        stackedDeck_rankCounts[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            stackedDeck_rankPlayers[i][j] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        stackedDeck_coinRanks[i] = 0;
        stackedDeck_turnRanks[i] = 0;
    }
    stackedDeck_pickerJumped = 0;
    stackedDeck_cardSfxState = 0;
    stackedDeck_launchSfxPlayed = 0;
    stackedDeck_pickerWaitFrames = 0;
    stackedDeck_lastHitStarted = 0;
    stackedDeck_CreateStageArea();
    stackedDeck_CreateBackground();
    stackedDeck_CreatePlayers();
    stackedDeck_CreateCards();
    stackedDeck_CreateCharacters();
    stackedDeck_CreatePoofEffect();
    stackedDeck_CreateHitEffect();
    stackedDeck_CreateQuestionSigns();
    stackedDeck_InitCamera();
    WipeCreateIn(0xFF, 16);
    obj->func = stackedDeck_UpdateGame;
}

// Does nothing. Nothing in this overlay calls it.
void stackedDeck_UnusedStubB(void) {
}

typedef struct CamViewDef {
    /* 0x00 */ f32 scissor[4];
    /* 0x10 */ f32 viewport[6];
    /* 0x28 */ f32 fov;
} CamViewDef; // sizeof 0x2C
extern CamViewDef stackedDeck_views[];
// Set up the screen view.
void stackedDeck_InitViews(void) {
    omObjData *obj;
    s32 i;

    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 1;
    omSetStatBit(obj, 0xA0);
    omCameraInit(1);
    omCameraViewAddMulti(1);
    for (i = 0; i < 1; i++) {
        ScissorSet(i, stackedDeck_views[i].scissor[0], stackedDeck_views[i].scissor[1], stackedDeck_views[i].scissor[2], stackedDeck_views[i].scissor[3]);
        ViewportSet(i, stackedDeck_views[i].viewport[0], stackedDeck_views[i].viewport[1], stackedDeck_views[i].viewport[2], stackedDeck_views[i].viewport[3], stackedDeck_views[i].viewport[4], stackedDeck_views[i].viewport[5]);
        Hu3DCamSetPerspective(i, stackedDeck_views[i].fov, 80.0f, 8000.0f);
    }
}

// Set up the view and lights, preload the message text and start the game.
void stackedDeck_InitEnvironment(void) {
    Hu3DAnimInit(0x32);
    HmfSprInit(0x32);
    omInitObjMan(0x32, 0);
    omSysObjInit();
    stackedDeck_InitViews();
    HmfLightMaxSet(1);
    HmfLightMaxSet(2);
    HmfLightColorSet(0, 0x90, 0x90, 0x90);
    HmfLightDirSet(0, 0.0f, 90.0f, 560.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, 0.0f, 90.0f, 560.0f);
    HmfLightColorSet(2, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(2, 0.0f, 90.0f, 560.0f);
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    GMesPreload(stackedDeck_PreloadChars, 0);
    GMesPreload(stackedDeck_PreloadChars, 1);
    omAddObj(0x3E8, 0, 0, -1, stackedDeck_InitGame);
    omAddObj(0x3E8, 0, 0, -1, stackedDeck_CheckExitRequest);
    stackedDeck_InitWork();
    MgFlowInit(&stackedDeck_FlowData);
}

const s16 stackedDeck_PreloadChars[] = { -32160, -32159, -32158, 0 };
