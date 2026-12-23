#include "common.h"
#include "overlays/minigame.h"

// Shared minigame code: the minigame flow (opening, playing, ending states), timer and record.
extern u16 MgFlowOpenTime;
extern u16 MgFlowStartTime;
extern u16 MgFlowPlayTime;
extern u16 MgFlowFinishTime;
extern u16 MgFlowResultTime;
extern s16 MgRecordTime;
extern u16 MgTimerSprGrps[];
extern s16 MgRecordNo;
extern s16 MgFlowMusicNo;
extern s16 MgFlowMusicTime;
extern s16 mgWinMesF;
extern s32 MgCountdownF;
extern s32 MgNewRecordF;
void MgTimerDigitsSet(s16, s16);
void MgTimerDigitsPulse(s16, s16);
void MgGaugeValueSet(s32, s32);
void MgGaugeUpdate(void);

extern s32 D_800EB924_minigame;
extern s16 MgFlowResultDelay;
extern s32 MgTimerPosX;
extern s32 MgTimerPosY;
extern MgFlowData *MgFlowPtr;
extern s16 MgTimerAnim;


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

extern u16 mgTimerSprPri;


// Sets up the minigame flow, the timer and record sprites, and the gauges. The byte at flow offset
// 5 chooses the gauges: high bits 0x80 four, 0x40 or 0x20 two; low bits their length.
void MgFlowInit(MgFlowData *flow) {
    flow->state = 0;
    MgFlowPtr = flow;
    if ((u8)flow->timeDisplay == 1) {
        MgRecordAnimLoad();
        MgTimerAnimLoad();
        MgRecordSprCreate(MgTimerPosX, MgTimerPosY);
        MgTimerSprCreate(MgTimerPosX, MgTimerPosY + 12);
        switch ((u32)omovl) {
            case 0x10:
                D_800EB92C_minigame = 1;
                MgRecordTime = GWMgRecordGet(MgRecordNo);
                break;
            case 0x23:
                D_800EB92C_minigame = 2;
                MgRecordTime = GWMgRecordGet(MgRecordNo);
                break;
            case 0x46:
                D_800EB92C_minigame = D_800CE20A_main + 5;
                MgRecordTime = GWMgRecordGet(MgRecordNo);
                break;
        }
        MgTimerDigitsSet(1, MgRecordTime);
        MgTimerDigitsSet(0, 0);
    }
    switch ((u8)MgFlowPtr->gaugeType & 0xF0) {
        case 0x80:
            MgGaugeInit(4, (u8)MgFlowPtr->gaugeType & 0xF);
            MgGaugeRangeSet(0, 0, 100.0f);
            MgGaugePosSet(0, 0x18, 0x10, 0);
            MgGaugeDraw(0);
            MgGaugeRangeSet(1, 0, 100.0f);
            MgGaugePosSet(1, 0x128 - ((u8)MgFlowPtr->gaugeType & 0xF) * 10, 0x10, 0);
            MgGaugeDraw(1);
            MgGaugeRangeSet(2, 0, 100.0f);
            MgGaugePosSet(2, 0x18, 0xC8, 0);
            MgGaugeDraw(2);
            MgGaugeRangeSet(3, 0, 100.0f);
            MgGaugePosSet(3, 0x128 - ((u8)MgFlowPtr->gaugeType & 0xF) * 10, 0xC8, 0);
            MgGaugeDraw(3);
            break;
        case 0x40:
            MgGaugeInit(2, (u8)MgFlowPtr->gaugeType & 0xF);
            MgGaugeRangeSet(0, 0, 100.0f);
            MgGaugePosSet(0, 0x18, 0x10, 0);
            MgGaugeDraw(0);
            MgGaugeRangeSet(1, 0, 100.0f);
            MgGaugePosSet(1, 0x128 - ((u8)MgFlowPtr->gaugeType & 0xF) * 10, 0x10, 0);
            MgGaugeDraw(1);
            break;
        case 0x20:
            MgGaugeInit(2, (u8)MgFlowPtr->gaugeType & 0xF);
            MgGaugeRangeSet(0, 0, 100.0f);
            MgGaugePosSet(0, 0x128 - ((u8)MgFlowPtr->gaugeType & 0xF) * 10, 0x10, 0);
            MgGaugeDraw(0);
            MgGaugeRangeSet(1, 0, 100.0f);
            MgGaugePosSet(1, 0x128 - ((u8)MgFlowPtr->gaugeType & 0xF) * 10, 0x82, 0);
            MgGaugeDraw(1);
            break;
    }
    MgFlowOpenTime = 0;
    MgFlowStartTime = 0;
    MgFlowPlayTime = 0;
    MgFlowFinishTime = 0;
    MgFlowResultTime = 0;
    MgFlowResultDelay = 0;
    mgWinMesF = 0;
}

// Sets where the timer is drawn.
void MgTimerPosSet(s32 x, s32 y) {
    MgTimerPosX = x;
    MgTimerPosY = y;
}

// Setter for a flow value (best guess).
void func_800E625C_minigame(s32 value) {
    D_800EB924_minigame = value;
}

// Loads the first timer digit graphics.
void MgTimerAnimLoad(void) {
    void *data;

    data = DataRead(0x31);
    MgTimerAnim = HuSprResRead(data);
    DataClose(data);
}

extern s16 MgRecordAnim;
void espFilePaletteScale(s16 id, f32 r, f32 g, f32 b);

// Loads the second digit graphics, recoloured.
void MgRecordAnimLoad(void) {
    void *data;

    data = DataRead(0x31);
    MgRecordAnim = HuSprResRead(data);
    DataClose(data);
    espFilePaletteScale(MgRecordAnim, 0.0f, 1.0f, 0.0f);
}

// Creates the timer sprite group.
s16 MgTimerSprCreate(s32 x, s32 y) {
    s16 grp;
    s16 pos;
    s16 i;

    grp = MgTimerSprGrps[0] = HuSprGrpCreate(7, 5);
    HuSprResSet(grp, 0, MgTimerAnim, 0);
    HuSprAttrReset(grp, 0, 0xFFFF);
    HuSprAttrSet(grp, 0, 0x8000);
    HuSprPosSet(grp, 0, x - 16, y);
    HuSprPriSet(grp, 0, mgTimerSprPri);
    pos = 4;
    for (i = 1; i < 7; i++) {
        HuSprPriSet(grp, i, mgTimerSprPri);
        HuSprResSet(grp, i, MgTimerAnim, 0);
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

    grp = MgTimerSprGrps[1] = HuSprGrpCreate(7, 5);
    HuSprResSet(grp, 0, MgRecordAnim, 0);
    HuSprAttrReset(grp, 0, 0xFFFF);
    HuSprAttrSet(grp, 0, 0x8000);
    HuSprPosSet(grp, 0, x - 16, y);
    HuSprPriSet(grp, 0, mgTimerSprPri);
    pos = 4;
    for (i = 1; i < 7; i++) {
        HuSprPriSet(grp, i, mgTimerSprPri);
        HuSprResSet(grp, i, MgRecordAnim, 0);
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
    s16 grp = MgTimerSprGrps[index];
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

extern f32 MgRecordPulseAngle;

// Same with a growing pulse, for a new record. digit, rem and sub are reused for the hundredths.
void MgTimerDigitsPulse(s16 index, s16 time) {
    s16 grp = MgTimerSprGrps[index];
    s16 digit;
    s16 rem;
    s16 sub;

    MgRecordPulseAngle += 10.0f;
    if (MgRecordPulseAngle > 180.0f) {
        MgRecordPulseAngle = 180.0f;
    }
    HuSprScaleSet(grp, 0, sindf(MgRecordPulseAngle) + 1.0f, sindf(MgRecordPulseAngle) + 1.0f);
    HuSprScaleSet(grp, 1, sindf(MgRecordPulseAngle) + 1.0f, sindf(MgRecordPulseAngle) + 1.0f);
    HuSprScaleSet(grp, 2, sindf(MgRecordPulseAngle) + 1.0f, sindf(MgRecordPulseAngle) + 1.0f);
    HuSprScaleSet(grp, 3, sindf(MgRecordPulseAngle) + 1.0f, sindf(MgRecordPulseAngle) + 1.0f);
    HuSprScaleSet(grp, 4, sindf(MgRecordPulseAngle) + 1.0f, sindf(MgRecordPulseAngle) + 1.0f);
    HuSprScaleSet(grp, 5, sindf(MgRecordPulseAngle) + 1.0f, sindf(MgRecordPulseAngle) + 1.0f);
    HuSprScaleSet(grp, 6, sindf(MgRecordPulseAngle) + 1.0f, sindf(MgRecordPulseAngle) + 1.0f);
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
    MgFlowPtr->openDelay = frames;
}

// Sets the time left, in frames.
void MgFlowTimerSet(s16 frames) {
    MgFlowPtr->timer = frames;
}

// Sets the frames to wait before the minigame closes.
void MgFlowCloseDelaySet(s16 frames) {
    MgFlowPtr->closeDelay = frames;
}

// Sets the type that chooses the start and finish messages.
void MgFlowTypeSet(s8 type) {
    MgFlowPtr->type = type;
}

// Current flow state.
u8 MgFlowStateGet(void) {
    return MgFlowPtr->state;
}

// Frames spent in the current state.
u16 MgFlowTimeGet(void) {
    u16 value;

    switch (MgFlowPtr->state) {
        case 0:
            value = MgFlowOpenTime;
            break;
        case 1:
            value = MgFlowStartTime;
            break;
        case 2:
            value = MgFlowPlayTime;
            break;
        case 3:
            value = MgFlowFinishTime;
            break;
        case 4:
        default:
            value = MgFlowResultTime;
            break;
    }
    return value;
}

// Sets the flow state.
void MgFlowStateSet(s8 state) {
    MgFlowPtr->state = state;
}

// Advances to the next state.
void MgFlowStateNext(void) {
    MgFlowPtr->state += 1;
}

// Sets the frames between the finish and the result message.
void MgFlowResultDelaySet(s32 frames) {
    MgFlowResultDelay = frames;
}

// Per-frame flow: start message, playing, finish and exit.
u8 MgFlowUpdate(void) {
    char *names[] = { "OPENING", "PLAYING", "DIRECTION", "ENDING" };
    s16 mes;

    if (omSysExitReq == 1) {
        MgFlowStateSet(5);
    }
    MgGaugeUpdate();
    switch (MgFlowPtr->state) {
        case 0:
            if (WipeStatGet() == 0) {
                if (MgFlowPtr->openDelay == 0) {
                    MgFlowStateSet(1);
                } else if (MgFlowPtr->openDelay != -1) {
                    MgFlowPtr->openDelay--;
                }
                MgFlowOpenTime++;
            }
            break;
        case 1:
            if (MgFlowStartTime == 0) {
                switch ((u8)MgFlowPtr->type) {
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
            } else if (MgFlowStartTime == 75.0) {
                MgFlowStateSet(2);
            }
            if (MgFlowMusicTime == MgFlowStartTime && MgFlowMusicNo != -1) {
                HuAudSeqPlay(MgFlowMusicNo);
            }
            MgFlowStartTime++;
            break;
        case 2:
            if (MgFlowPlayTime == 0 && (u8)MgFlowPtr->timeDisplay == 2) {
                GMesCreate(0x1A, 30, 160, 24);
            }
            switch ((u8)MgFlowPtr->timeDisplay) {
                case 0:
                    break;
                case 1:
                    MgTimerDigitsSet(0, MgFlowPlayTime * 2);
                    if (MgFlowPtr->timeLimit == MgFlowPlayTime) {
                        MgFlowStateSet(3);
                    }
                    break;
                case 2:
                    GMesTimerValueSet(MgFlowPtr->timer / 30 + 1);
                    break;
            }
            if (MgFlowPtr->timeLimit != -1) {
                if (MgFlowPtr->timeLimit - 900 == MgFlowPlayTime) {
                    GMesCreate(0x1A, 30, 160, 24);
                    MgCountdownF = 1;
                } else if (MgFlowPtr->timeLimit - 900 < MgFlowPlayTime) {
                    GMesTimerValueSet((MgFlowPtr->timeLimit - MgFlowPlayTime) / 30 + 1);
                }
            }
            if (MgFlowPtr->timer != -1) {
                switch ((u8)MgFlowPtr->timerMode) {
                    case 2:
                        break;
                    case 0:
                        if (MgFlowPtr->timer >= MgFlowPtr->timeLimit) {
                            MgFlowStateSet(3);
                        } else {
                            MgFlowPtr->timer++;
                        }
                        break;
                    case 1:
                        if (MgFlowPtr->timer == 0) {
                            MgFlowStateSet(3);
                            GMesTimerValueSet(0);
                        } else {
                            MgFlowPtr->timer--;
                        }
                        break;
                }
            }
            MgFlowPlayTime++;
            break;
        case 3:
            if (MgFlowFinishTime == 0) {
                MgFlowPlayTime--;
                if (MgFlowPlayTime * 2 < MgRecordTime) {
                    MgFlowPtr->newRecordF = 1;
                    ((void (*)(s16, u16))GWMgRecordSet)(MgRecordNo, MgFlowPlayTime * 2);
                    MgFlowPtr->closeDelay += 75.0;
                    MgNewRecordF = 1;
                }
                if ((u8)MgFlowPtr->timeDisplay == 2 || MgCountdownF != 0) {
                    GMesTimerEnd();
                }
                switch ((u8)MgFlowPtr->type) {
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
            if (MgFlowPtr->finishDelay == 0) {
                MgFlowStateSet(4);
            } else if (MgFlowPtr->finishDelay != -1) {
                MgFlowPtr->finishDelay--;
            }
            MgFlowFinishTime++;
            break;
        case 4:
            mgWinMesF = 0;
            if (MgFlowResultTime == 0 && (u8)MgFlowPtr->newRecordF == 1) {
                MgFlowResultDelay = 75;
                GMesCreate(0x1B);
            }
            if (MgFlowResultTime == (u16)MgFlowResultDelay) {
                switch ((u8)MgFlowPtr->resultType) {
                    case 0:
                        GMesCreate(0x16, GwPlayer[(u8)MgFlowPtr->winner].chr);
                        if ((u8)MgFlowPtr->newRecordF == 1) {
                            HuAudSeqPlay(0x6A);
                        } else if ((u8)MgFlowPtr->type == 4) {
                            HuAudSeqPlay(0x67);
                        } else {
                            HuAudSeqPlay(0x65);
                        }
                        break;
                    case 1:
                        GMesCreate(0x1E, GwPlayer[(u8)MgFlowPtr->winner].chr,
                                   GwPlayer[(u8)MgFlowPtr->otherWinners[0]].chr);
                        if ((u8)MgFlowPtr->newRecordF == 1) {
                            HuAudSeqPlay(0x6A);
                        } else {
                            HuAudSeqPlay(0x66);
                        }
                        break;
                    case 2:
                        GMesCreate(0x22, GwPlayer[(u8)MgFlowPtr->winner].chr,
                                   GwPlayer[(u8)MgFlowPtr->otherWinners[0]].chr,
                                   GwPlayer[(u8)MgFlowPtr->otherWinners[1]].chr);
                        HuAudSeqPlay(0x66);
                        break;
                    case 3:
                        GMesCreate(0x23, GwPlayer[(u8)MgFlowPtr->winner].chr,
                                   GwPlayer[(u8)MgFlowPtr->otherWinners[0]].chr,
                                   GwPlayer[(u8)MgFlowPtr->otherWinners[1]].chr,
                                   GwPlayer[(u8)MgFlowPtr->otherWinners[2]].chr);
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
                mgWinMesF = 1;
            }
            if (MgFlowPtr->closeDelay == 0) {
                MgFlowStateSet(5);
            } else if (MgFlowPtr->closeDelay != -1) {
                MgFlowPtr->closeDelay--;
            }
            if (MgNewRecordF != 0) {
                MgTimerDigitsPulse(1, MgFlowPlayTime * 2);
            }
            MgFlowResultTime++;
            break;
        case 5:
            break;
    }
    switch ((u8)MgFlowPtr->gaugeType & 0xF0) {
        case 0x80:
            MgGaugeValueSet(2, MgFlowPtr->gaugeValue2);
            MgGaugeValueSet(3, MgFlowPtr->gaugeValue3);
        case 0x20:
        case 0x40:
            MgGaugeValueSet(0, MgFlowPtr->gaugeValue0);
            MgGaugeValueSet(1, MgFlowPtr->gaugeValue1);
            break;
    }
    return MgFlowPtr->state;
}
