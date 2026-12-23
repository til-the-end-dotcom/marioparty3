#include "common.h"
#include "overlays/minigame.h"

// Shared minigame code: the minigame flow (opening, playing, ending states), timer and record.
extern u16 D_800EB910_minigame;
extern u16 D_800EB912_minigame;
extern u16 D_800EB914_minigame;
extern u16 D_800EB916_minigame;
extern u16 D_800EB918_minigame;
extern s16 D_800EB92A_minigame;
extern u16 D_800EBDE8_minigame[];
extern s16 D_800EB92E_minigame;
extern s16 D_800EB930_minigame;
extern s16 D_800EB932_minigame;
extern s16 D_800EB934_minigame;
extern s32 D_800EB93C_minigame;
extern s32 D_800EB940_minigame;
void MgTimerDigitsSet(s16, s16);
void MgTimerDigitsPulse(s16, s16);
void MgGaugeValueSet(s32, s32);
void MgGaugeUpdate(void);

extern s32 D_800EB924_minigame;
extern s16 D_800EB91A_minigame;
extern s32 D_800EB91C_minigame;
extern s32 D_800EB920_minigame;
extern MgFlowData *D_800EBDE0_minigame;
extern s16 D_800EBDE4_minigame;


extern u8 D_800CE20A_main;
extern s32 omovl;
extern s32 D_800EB92C_minigame;
void MgTimerAnimLoad(void);
void MgRecordAnimLoad(void);
s16 MgTimerSprCreate(s32, s32);
s16 MgRecordSprCreate(s32, s32);
void MgGaugeInit(s32, s32);
void MgGaugeRangeSet(s32, s32, f32);
void MgGaugePosSet(s32, s32, s32, s32);
void MgGaugeDraw(s32);

extern u16 D_800EB926_minigame;


// Sets up the minigame flow, the timer and record sprites, and the gauges. The byte at flow offset
// 5 chooses the gauges: high bits 0x80 four, 0x40 or 0x20 two; low bits their length.
void MgFlowInit(MgFlowData *flow) {
    flow->state = 0;
    D_800EBDE0_minigame = flow;
    if ((u8)flow->timeDisplay == 1) {
        MgRecordAnimLoad();
        MgTimerAnimLoad();
        MgRecordSprCreate(D_800EB91C_minigame, D_800EB920_minigame);
        MgTimerSprCreate(D_800EB91C_minigame, D_800EB920_minigame + 12);
        switch ((u32)omovl) {
            case 0x10:
                D_800EB92C_minigame = 1;
                D_800EB92A_minigame = GWMgRecordGet(D_800EB92E_minigame);
                break;
            case 0x23:
                D_800EB92C_minigame = 2;
                D_800EB92A_minigame = GWMgRecordGet(D_800EB92E_minigame);
                break;
            case 0x46:
                D_800EB92C_minigame = D_800CE20A_main + 5;
                D_800EB92A_minigame = GWMgRecordGet(D_800EB92E_minigame);
                break;
        }
        MgTimerDigitsSet(1, D_800EB92A_minigame);
        MgTimerDigitsSet(0, 0);
    }
    switch ((u8)D_800EBDE0_minigame->unk05 & 0xF0) {
        case 0x80:
            MgGaugeInit(4, (u8)D_800EBDE0_minigame->unk05 & 0xF);
            MgGaugeRangeSet(0, 0, 100.0f);
            MgGaugePosSet(0, 0x18, 0x10, 0);
            MgGaugeDraw(0);
            MgGaugeRangeSet(1, 0, 100.0f);
            MgGaugePosSet(1, 0x128 - ((u8)D_800EBDE0_minigame->unk05 & 0xF) * 10, 0x10, 0);
            MgGaugeDraw(1);
            MgGaugeRangeSet(2, 0, 100.0f);
            MgGaugePosSet(2, 0x18, 0xC8, 0);
            MgGaugeDraw(2);
            MgGaugeRangeSet(3, 0, 100.0f);
            MgGaugePosSet(3, 0x128 - ((u8)D_800EBDE0_minigame->unk05 & 0xF) * 10, 0xC8, 0);
            MgGaugeDraw(3);
            break;
        case 0x40:
            MgGaugeInit(2, (u8)D_800EBDE0_minigame->unk05 & 0xF);
            MgGaugeRangeSet(0, 0, 100.0f);
            MgGaugePosSet(0, 0x18, 0x10, 0);
            MgGaugeDraw(0);
            MgGaugeRangeSet(1, 0, 100.0f);
            MgGaugePosSet(1, 0x128 - ((u8)D_800EBDE0_minigame->unk05 & 0xF) * 10, 0x10, 0);
            MgGaugeDraw(1);
            break;
        case 0x20:
            MgGaugeInit(2, (u8)D_800EBDE0_minigame->unk05 & 0xF);
            MgGaugeRangeSet(0, 0, 100.0f);
            MgGaugePosSet(0, 0x128 - ((u8)D_800EBDE0_minigame->unk05 & 0xF) * 10, 0x10, 0);
            MgGaugeDraw(0);
            MgGaugeRangeSet(1, 0, 100.0f);
            MgGaugePosSet(1, 0x128 - ((u8)D_800EBDE0_minigame->unk05 & 0xF) * 10, 0x82, 0);
            MgGaugeDraw(1);
            break;
    }
    D_800EB910_minigame = 0;
    D_800EB912_minigame = 0;
    D_800EB914_minigame = 0;
    D_800EB916_minigame = 0;
    D_800EB918_minigame = 0;
    D_800EB91A_minigame = 0;
    D_800EB934_minigame = 0;
}

// Sets where the timer is drawn.
void MgTimerPosSet(s32 x, s32 y) {
    D_800EB91C_minigame = x;
    D_800EB920_minigame = y;
}

// Setter for a flow value (best guess).
void func_800E625C_minigame(s32 value) {
    D_800EB924_minigame = value;
}

// Loads the first timer digit graphics.
void MgTimerAnimLoad(void) {
    void *data;

    data = DataRead(0x31);
    D_800EBDE4_minigame = HuSprResRead(data);
    DataClose(data);
}

extern s16 D_800EBDE6_minigame;
void espFilePaletteScale(s16 id, f32 r, f32 g, f32 b);

// Loads the second digit graphics, recoloured.
void MgRecordAnimLoad(void) {
    void *data;

    data = DataRead(0x31);
    D_800EBDE6_minigame = HuSprResRead(data);
    DataClose(data);
    espFilePaletteScale(D_800EBDE6_minigame, 0.0f, 1.0f, 0.0f);
}

// Creates the timer sprite group.
s16 MgTimerSprCreate(s32 x, s32 y) {
    s16 grp;
    s16 pos;
    s16 i;

    grp = D_800EBDE8_minigame[0] = HuSprGrpCreate(7, 5);
    HuSprResSet(grp, 0, D_800EBDE4_minigame, 0);
    HuSprAttrReset(grp, 0, 0xFFFF);
    HuSprAttrSet(grp, 0, 0x8000);
    HuSprPosSet(grp, 0, x - 16, y);
    HuSprPriSet(grp, 0, D_800EB926_minigame);
    pos = 4;
    for (i = 1; i < 7; i++) {
        HuSprPriSet(grp, i, D_800EB926_minigame);
        HuSprResSet(grp, i, D_800EBDE4_minigame, 0);
        HuSprPosSet(grp, i, pos, 0);
        HuSprAttrReset(grp, i, 0xFFFF);
        HuSprAttrSet(grp, i, 0x8000);
        if (i == 3) {
            pos += 8;
        } else {
            pos += 12;
        }
        HuSprParentSet(grp, i, 0);
    }
    HuSprAttrReset(grp, 2, 0x8000);
    return grp;
}

// Creates the record sprite group.
s16 MgRecordSprCreate(s32 x, s32 y) {
    s16 grp;
    s16 pos;
    s16 i;

    grp = D_800EBDE8_minigame[1] = HuSprGrpCreate(7, 5);
    HuSprResSet(grp, 0, D_800EBDE6_minigame, 0);
    HuSprAttrReset(grp, 0, 0xFFFF);
    HuSprAttrSet(grp, 0, 0x8000);
    HuSprPosSet(grp, 0, x - 16, y);
    HuSprPriSet(grp, 0, D_800EB926_minigame);
    pos = 4;
    for (i = 1; i < 7; i++) {
        HuSprPriSet(grp, i, D_800EB926_minigame);
        HuSprResSet(grp, i, D_800EBDE6_minigame, 0);
        HuSprPosSet(grp, i, pos, 0);
        HuSprAttrReset(grp, i, 0xFFFF);
        HuSprAttrSet(grp, i, 0x8000);
        if (i == 3) {
            pos += 8;
        } else {
            pos += 12;
        }
        HuSprParentSet(grp, i, 0);
    }
    HuSprAttrReset(grp, 2, 0x8000);
    return grp;
}

// Writes a time in frames into a sprite group.
void MgTimerDigitsSet(s16 index, s16 time) {
    s16 grp = D_800EBDE8_minigame[index];
    s16 digit;
    s16 rem;

    HuSprAttrReset(grp, 0, 0x8000);
    digit = time / 3600;
    HuSprAnmSet(grp, 0, digit, 0);
    HuSprAnmModeSet(grp, 0, 1);
    time = time - digit * 3600;
    HuSprAttrReset(grp, 1, 0x8000);
    HuSprAnmSet(grp, 1, 10, 0);
    HuSprAnmModeSet(grp, 1, 1);
    HuSprAttrReset(grp, 2, 0x8000);
    digit = time / 600;
    HuSprAnmSet(grp, 2, digit, 0);
    HuSprAnmModeSet(grp, 2, 1);
    time -= digit * 600;
    digit = time / 60;
    rem = digit;
    HuSprAttrReset(grp, 3, 0x8000);
    HuSprAnmSet(grp, 3, rem, 0);
    HuSprAnmModeSet(grp, 3, 1);
    rem = time * 100 / 60 - digit * 100;
    HuSprAttrReset(grp, 4, 0x8000);
    HuSprAnmSet(grp, 4, 11, 0);
    HuSprAnmModeSet(grp, 4, 1);
    HuSprAttrReset(grp, 5, 0x8000);
    digit = rem / 10;
    HuSprAnmSet(grp, 5, digit, 0);
    HuSprAnmModeSet(grp, 5, 1);
    digit = rem % 10;
    HuSprAttrReset(grp, 6, 0x8000);
    HuSprAnmSet(grp, 6, digit, 0);
    HuSprAnmModeSet(grp, 6, 1);
}

extern f32 D_800EB938_minigame;

// Same with a growing pulse, for a new record. digit, rem and sub are reused for the hundredths.
void MgTimerDigitsPulse(s16 index, s16 time) {
    s16 grp = D_800EBDE8_minigame[index];
    s16 digit;
    s16 rem;
    s16 sub;

    D_800EB938_minigame += 10.0f;
    if (D_800EB938_minigame > 180.0f) {
        D_800EB938_minigame = 180.0f;
    }
    HuSprScaleSet(grp, 0, sindf(D_800EB938_minigame) + 1.0f, sindf(D_800EB938_minigame) + 1.0f);
    HuSprScaleSet(grp, 1, sindf(D_800EB938_minigame) + 1.0f, sindf(D_800EB938_minigame) + 1.0f);
    HuSprScaleSet(grp, 2, sindf(D_800EB938_minigame) + 1.0f, sindf(D_800EB938_minigame) + 1.0f);
    HuSprScaleSet(grp, 3, sindf(D_800EB938_minigame) + 1.0f, sindf(D_800EB938_minigame) + 1.0f);
    HuSprScaleSet(grp, 4, sindf(D_800EB938_minigame) + 1.0f, sindf(D_800EB938_minigame) + 1.0f);
    HuSprScaleSet(grp, 5, sindf(D_800EB938_minigame) + 1.0f, sindf(D_800EB938_minigame) + 1.0f);
    HuSprScaleSet(grp, 6, sindf(D_800EB938_minigame) + 1.0f, sindf(D_800EB938_minigame) + 1.0f);
    HuSprAttrReset(grp, 0, 0x8000);
    digit = time / 3600;
    HuSprAnmSet(grp, 0, digit, 0);
    HuSprAnmModeSet(grp, 0, 1);
    rem = time - digit * 3600;
    HuSprAttrReset(grp, 1, 0x8000);
    HuSprAnmSet(grp, 1, 10, 0);
    HuSprAnmModeSet(grp, 1, 1);
    HuSprAttrReset(grp, 2, 0x8000);
    digit = rem / 600;
    HuSprAnmSet(grp, 2, digit, 0);
    HuSprAnmModeSet(grp, 2, 1);
    rem -= digit * 600;
    sub = rem / 60;
    digit = sub;
    HuSprAttrReset(grp, 3, 0x8000);
    HuSprAnmSet(grp, 3, digit, 0);
    HuSprAnmModeSet(grp, 3, 1);
    digit = rem * 100 / 60 - sub * 100;
    HuSprAttrReset(grp, 4, 0x8000);
    HuSprAnmSet(grp, 4, 11, 0);
    HuSprAnmModeSet(grp, 4, 1);
    HuSprAttrReset(grp, 5, 0x8000);
    sub = digit / 10;
    HuSprAnmSet(grp, 5, sub, 0);
    HuSprAnmModeSet(grp, 5, 1);
    rem = digit % 10;
    HuSprAttrReset(grp, 6, 0x8000);
    HuSprAnmSet(grp, 6, rem, 0);
    HuSprAnmModeSet(grp, 6, 1);
}

// Frames to wait before the start.
void MgFlowOpenDelaySet(s16 frames) {
    D_800EBDE0_minigame->openDelay = frames;
}

// Sets the time left, in frames.
void MgFlowTimerSet(s16 frames) {
    D_800EBDE0_minigame->timer = frames;
}

// Sets the frames to wait before the minigame closes.
void MgFlowCloseDelaySet(s16 frames) {
    D_800EBDE0_minigame->closeDelay = frames;
}

// Sets the type that chooses the start and finish messages.
void MgFlowTypeSet(s8 type) {
    D_800EBDE0_minigame->type = type;
}

// Current flow state.
u8 MgFlowStateGet(void) {
    return D_800EBDE0_minigame->state;
}

// Frames spent in the current state.
u16 MgFlowTimeGet(void) {
    u16 value;

    switch (D_800EBDE0_minigame->state) {
        case 0:
            value = D_800EB910_minigame;
            break;
        case 1:
            value = D_800EB912_minigame;
            break;
        case 2:
            value = D_800EB914_minigame;
            break;
        case 3:
            value = D_800EB916_minigame;
            break;
        case 4:
        default:
            value = D_800EB918_minigame;
            break;
    }
    return value;
}

// Sets the flow state.
void MgFlowStateSet(s8 state) {
    D_800EBDE0_minigame->state = state;
}

// Advances to the next state.
void MgFlowStateNext(void) {
    D_800EBDE0_minigame->state += 1;
}

// Sets the frames between the finish and the result message.
void MgFlowResultDelaySet(s32 frames) {
    D_800EB91A_minigame = frames;
}

// Per-frame flow: start message, playing, finish and exit.
u8 MgFlowUpdate(void) {
    char *names[] = { "OPENING", "PLAYING", "DIRECTION", "ENDING" };
    s16 mes;

    if (D_800D530C_main == 1) {
        MgFlowStateSet(5);
    }
    MgGaugeUpdate();
    switch (D_800EBDE0_minigame->state) {
        case 0:
            if (WipeStatGet() == 0) {
                if (D_800EBDE0_minigame->openDelay == 0) {
                    MgFlowStateSet(1);
                } else if (D_800EBDE0_minigame->openDelay != -1) {
                    D_800EBDE0_minigame->openDelay--;
                }
                D_800EB910_minigame++;
            }
            break;
        case 1:
            if (D_800EB912_minigame == 0) {
                switch ((u8)D_800EBDE0_minigame->type) {
                    case 0:
                        mes = 3;
                        break;
                    case 1:
                        mes = 5;
                        break;
                    case 2:
                        mes = 4;
                        break;
                    case 3:
                        mes = 8;
                        break;
                    case 4:
                        mes = 6;
                        break;
                    case 6:
                        mes = 9;
                        break;
                    case 5:
                    case 7:
                        mes = 7;
                        break;
                }
                GMesCreate(mes);
            } else if (D_800EB912_minigame == 75.0) {
                MgFlowStateSet(2);
            }
            if (D_800EB932_minigame == D_800EB912_minigame && D_800EB930_minigame != -1) {
                HuAudSeqPlay(D_800EB930_minigame);
            }
            D_800EB912_minigame++;
            break;
        case 2:
            if (D_800EB914_minigame == 0 && (u8)D_800EBDE0_minigame->timeDisplay == 2) {
                GMesCreate(0x1A, 30, 160, 24);
            }
            switch ((u8)D_800EBDE0_minigame->timeDisplay) {
                case 0:
                    break;
                case 1:
                    MgTimerDigitsSet(0, D_800EB914_minigame * 2);
                    if (D_800EBDE0_minigame->timeLimit == D_800EB914_minigame) {
                        MgFlowStateSet(3);
                    }
                    break;
                case 2:
                    GMesTimerValueSet(D_800EBDE0_minigame->timer / 30 + 1);
                    break;
            }
            if (D_800EBDE0_minigame->timeLimit != -1) {
                if (D_800EBDE0_minigame->timeLimit - 900 == D_800EB914_minigame) {
                    GMesCreate(0x1A, 30, 160, 24);
                    D_800EB93C_minigame = 1;
                } else if (D_800EBDE0_minigame->timeLimit - 900 < D_800EB914_minigame) {
                    GMesTimerValueSet((D_800EBDE0_minigame->timeLimit - D_800EB914_minigame) / 30 + 1);
                }
            }
            if (D_800EBDE0_minigame->timer != -1) {
                switch ((u8)D_800EBDE0_minigame->timerMode) {
                    case 2:
                        break;
                    case 0:
                        if (D_800EBDE0_minigame->timer >= D_800EBDE0_minigame->timeLimit) {
                            MgFlowStateSet(3);
                        } else {
                            D_800EBDE0_minigame->timer++;
                        }
                        break;
                    case 1:
                        if (D_800EBDE0_minigame->timer == 0) {
                            MgFlowStateSet(3);
                            GMesTimerValueSet(0);
                        } else {
                            D_800EBDE0_minigame->timer--;
                        }
                        break;
                }
            }
            D_800EB914_minigame++;
            break;
        case 3:
            if (D_800EB916_minigame == 0) {
                D_800EB914_minigame--;
                if (D_800EB914_minigame * 2 < D_800EB92A_minigame) {
                    D_800EBDE0_minigame->unk04 = 1;
                    ((void (*)(s16, u16))GWMgRecordSet)(D_800EB92E_minigame, D_800EB914_minigame * 2);
                    D_800EBDE0_minigame->closeDelay += 75.0;
                    D_800EB940_minigame = 1;
                }
                if ((u8)D_800EBDE0_minigame->timeDisplay == 2 || D_800EB93C_minigame != 0) {
                    GMesTimerEnd();
                }
                switch ((u8)D_800EBDE0_minigame->type) {
                    case 0:
                        mes = 0xE;
                        break;
                    case 1:
                        mes = 0x10;
                        break;
                    case 2:
                        mes = 0xF;
                        break;
                    case 3:
                        mes = 0x13;
                        break;
                    case 4:
                        mes = 0x11;
                        break;
                    case 6:
                        mes = 0x14;
                        break;
                    case 5:
                    case 7:
                        mes = 0x12;
                        break;
                }
                GMesCreate(mes);
                HuAudSeqFadeOut(120);
            }
            if (D_800EBDE0_minigame->finishDelay == 0) {
                MgFlowStateSet(4);
            } else if (D_800EBDE0_minigame->finishDelay != -1) {
                D_800EBDE0_minigame->finishDelay--;
            }
            D_800EB916_minigame++;
            break;
        case 4:
            D_800EB934_minigame = 0;
            if (D_800EB918_minigame == 0 && (u8)D_800EBDE0_minigame->unk04 == 1) {
                D_800EB91A_minigame = 75;
                GMesCreate(0x1B);
            }
            if (D_800EB918_minigame == (u16)D_800EB91A_minigame) {
                switch ((u8)D_800EBDE0_minigame->resultType) {
                    case 0:
                        GMesCreate(0x16, GwPlayer[(u8)D_800EBDE0_minigame->winner].chr);
                        if ((u8)D_800EBDE0_minigame->unk04 == 1) {
                            HuAudSeqPlay(0x6A);
                        } else if ((u8)D_800EBDE0_minigame->type == 4) {
                            HuAudSeqPlay(0x67);
                        } else {
                            HuAudSeqPlay(0x65);
                        }
                        break;
                    case 1:
                        GMesCreate(0x1E, GwPlayer[(u8)D_800EBDE0_minigame->winner].chr,
                                   GwPlayer[(u8)D_800EBDE0_minigame->otherWinners[0]].chr);
                        if ((u8)D_800EBDE0_minigame->unk04 == 1) {
                            HuAudSeqPlay(0x6A);
                        } else {
                            HuAudSeqPlay(0x66);
                        }
                        break;
                    case 2:
                        GMesCreate(0x22, GwPlayer[(u8)D_800EBDE0_minigame->winner].chr,
                                   GwPlayer[(u8)D_800EBDE0_minigame->otherWinners[0]].chr,
                                   GwPlayer[(u8)D_800EBDE0_minigame->otherWinners[1]].chr);
                        HuAudSeqPlay(0x66);
                        break;
                    case 3:
                        GMesCreate(0x23, GwPlayer[(u8)D_800EBDE0_minigame->winner].chr,
                                   GwPlayer[(u8)D_800EBDE0_minigame->otherWinners[0]].chr,
                                   GwPlayer[(u8)D_800EBDE0_minigame->otherWinners[1]].chr,
                                   GwPlayer[(u8)D_800EBDE0_minigame->otherWinners[2]].chr);
                        HuAudSeqPlay(0x66);
                        break;
                    case 4:
                        GMesCreate(0x20);
                        HuAudSeqPlay(0x6C);
                        break;
                    case 5:
                        GMesCreate(0x24);
                        HuAudSeqPlay(0x68);
                        break;
                    case 6:
                        GMesCreate(0x25);
                        HuAudSeqPlay(0x69);
                        break;
                    case 7:
                        GMesCreate(0x1D);
                        HuAudSeqPlay(0x6B);
                        break;
                    case 8:
                        GMesCreate(0x17);
                        break;
                    case 9:
                        break;
                }
                D_800EB934_minigame = 1;
            }
            if (D_800EBDE0_minigame->closeDelay == 0) {
                MgFlowStateSet(5);
            } else if (D_800EBDE0_minigame->closeDelay != -1) {
                D_800EBDE0_minigame->closeDelay--;
            }
            if (D_800EB940_minigame != 0) {
                MgTimerDigitsPulse(1, D_800EB914_minigame * 2);
            }
            D_800EB918_minigame++;
            break;
        case 5:
            break;
    }
    switch ((u8)D_800EBDE0_minigame->unk05 & 0xF0) {
        case 0x80:
            MgGaugeValueSet(2, D_800EBDE0_minigame->gaugeValue2);
            MgGaugeValueSet(3, D_800EBDE0_minigame->gaugeValue3);
        case 0x20:
        case 0x40:
            MgGaugeValueSet(0, D_800EBDE0_minigame->gaugeValue0);
            MgGaugeValueSet(1, D_800EBDE0_minigame->gaugeValue1);
            break;
    }
    return D_800EBDE0_minigame->state;
}
