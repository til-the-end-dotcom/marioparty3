#include "game/audio.h"
#include "game/vibrator.h"
#include "common.h" // TODO: remove.

typedef struct {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ s32 unk08;
    /* 0x0C */ char unk0C[0x1D];
} UnkAudStruct; // Size unknown (min: 0x29, max: 0x30)

void HuSndConfigSet(str800D5298 *);
s32 HuSndMusStart(s32);
s32 HuSndSePlay(s32);
s32 HuSndSePlayEx(s16, UnkAudStruct *);
void HuSndSePitchSet(s16, s16);
void HuSndSePanSet(s16, s16);
void HuSndSeStop(s16);

extern u8 D_800D09A8_main;
extern str800D5298 D_800D5298_main;
extern s32 D_800D52C0_main;
extern s16 D_800D037E_main;
void HuSndMusMasterVolSet(s8);
extern u16 D_800A1906_main;
extern s16 D_800CE218_main[];
typedef struct {
    /* 0x00 */ f32 *unk00;
    /* 0x04 */ f32 *unk04;
    /* 0x08 */ f32 *unk08;
    /* 0x0C */ f32 *unk0C;
    /* 0x10 */ u8 *unk10;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ s16 unk34;
} UnkStruct_800D6A40_5C;

typedef struct {
    /* 0x00 */ char unk00[0x5C];
    /* 0x5C */ UnkStruct_800D6A40_5C *unk5C;
} UnkStruct_800D6A40;

extern UnkStruct_800D6A40 *D_800D6A40_main;
extern s8 D_800D6A4C_main[];
extern s8 D_800D123C_main[];
extern s16 D_800CCF7C_main[];
extern s16 D_800CDD5C_main[];
extern s16 D_800CB9A4_main[];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];
extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[4];
extern s16 D_800D1244_main[];
extern s16 D_800B23D0_main[];
s32 HuSndMusStateGet(s16);
s32 HuSndSeStateGet(s16 arg0);
s32 HuSndSeChanFind(s16);
void HuSndSeVolSet(s32, s16);
void HuSndMusTempoSet(s16, s16);

u16 D_800A1900_main = 1;
u16 D_800A1902_main = 1;
s16 D_800A1904_main = -1; // active musId
u16 D_800A1906_main = 1;  // stat/attr
s16 D_800A1908_main = 0;
s16 D_800A190A_main = 0;
s16 D_800A190C_main = 1;
s16 D_800A190E_main = 1;
s16 D_800A1910_main = 0x40;

// Starts music on the main sequence slot, unless it is already the current track.
// Returns the sequence slot, 0 if music is disabled or unchanged, or -1 for id 0.
s16 HuAudSeqPlay(s16 musId) {
    if (D_800A1900_main == 0) {
        return 0;
    }
    if (D_800A1904_main == musId) {
        return 0;
    }
    if (musId == 0) {
        return -1;
    }
    HuSndMusStop(D_800CDBC8_main);
    D_800A1904_main = musId;
    D_800A1906_main |= 2;
    D_800A1906_main &= ~(1 | 8);
    D_800CDBC8_main = HuSndMusStart(musId);
    return D_800CDBC8_main;
}

// Starts a second sequence, such as a jingle, without stopping the main one. Returns its slot.
s16 HuAudSubSeqPlay(s16 musId) {
    if (musId == 0) {
        return -1;
    }
    if (D_800A1900_main == 0) {
        return 0;
    }
    D_800A1906_main |= 0x20;
    D_800A1906_main &= ~(0x10 | 0x80);
    D_800D037E_main = HuSndMusStart(musId);
    if (D_800D6A40_main != NULL) {
        D_800D6A40_main->unk5C->unk34 = -1;
    }
    return D_800D037E_main;
}

// Fade the main music back in over arg0 frames once the second sequence has finished.
void HuAudSubSeqResumeSet(s32 arg0) {
    if (D_800D6A40_main != NULL) {
        D_800D6A40_main->unk5C->unk34 = arg0;
    }
}

// Fades the main music to silence over arg0 frames without stopping it (0 = at once).
void HuAudSeqVolFadeOut(s16 arg0) {
    UnkStruct_800D6A40_5C *p;
    f32 vol;

    if (D_800D6A40_main != NULL) {
        p = D_800D6A40_main->unk5C;
        vol = HuSndMusVolGet(D_800CDBC8_main);
        p->unk2C = vol;
        p->unk24 = vol;
        p->unk18 = arg0;
        if (arg0 == 0) {
            p->unk1C = -vol;
            p->unk2C = 0.0f;
            HuSndMusVolSet(D_800CDBC8_main, 0);
        } else {
            p->unk1C = -vol / arg0;
            p->unk14 = 1;
        }
    }
}

// Fades the main music back to the volume it had before HuAudSeqVolFadeOut (0 = at once).
void HuAudSeqVolFadeIn(s16 arg0) {
    UnkStruct_800D6A40_5C *p;

    if (D_800D6A40_main != NULL) {
        p = D_800D6A40_main->unk5C;
        if (arg0 == 0) {
            p->unk2C = p->unk24;
            HuSndMusVolSet(D_800CDBC8_main, p->unk24);
        } else {
            if (arg0 < 0) {
                p->unk1C = -p->unk1C;
            } else {
                p->unk1C = p->unk24 / arg0;
            }
            p->unk14 = 1;
        }
    }
}

// Same as HuAudSeqVolFadeOut for the second sequence.
void HuAudSubSeqVolFadeOut(s16 arg0) {
    UnkStruct_800D6A40_5C *p;
    f32 vol;

    if (D_800D6A40_main != NULL) {
        p = D_800D6A40_main->unk5C;
        vol = HuSndMusVolGet(D_800D037E_main);
        p->unk30 = vol;
        p->unk28 = vol;
        p->unk1A = arg0;
        if (arg0 == 0) {
            p->unk20 = -vol;
            p->unk30 = 0.0f;
            HuSndMusVolSet(D_800D037E_main, 0);
        } else {
            p->unk20 = -vol / arg0;
            p->unk16 = 1;
        }
    }
}

// Same as HuAudSeqVolFadeIn for the second sequence.
void HuAudSubSeqVolFadeIn(s16 arg0) {
    UnkStruct_800D6A40_5C *p;

    if (D_800D6A40_main != NULL) {
        p = D_800D6A40_main->unk5C;
        if (arg0 == 0) {
            p->unk30 = p->unk28;
            HuSndMusVolSet(D_800D037E_main, p->unk28);
        } else {
            if (arg0 < 0) {
                p->unk20 = -p->unk20;
            } else {
                p->unk20 = p->unk28 / arg0;
            }
            p->unk16 = 1;
        }
    }
}

// Starts the second sequence muted, remembering full volume so it can be faded in.
void HuAudSubSeqPlaySilent(s32 arg0) {
    HuAudSubSeqPlay((s32)(s16)arg0);
    HuSndMusVolSet(D_800D037E_main, 0x7F);
    HuAudSubSeqVolFadeOut(0);
}

// Stops the main music.
void HuAudSeqStop(void) {
    D_800A1904_main = -1;
    HuSndMusStop(D_800CDBC8_main);
    D_800A1906_main &= ~(2 | 8);
    D_800A1906_main |= 1;
}

// Fades the main music out and stops it.
void HuAudSeqFadeOut(s16 speed) {
    D_800A1904_main = -1;
    HuSndMusFadeOut(D_800CDBC8_main, speed);
    D_800A1906_main |= 8;
}

// Sets the main music volume.
void HuAudSeqVolSet(s8 arg0) {
    HuSndMusVolSet(D_800CDBC8_main, (s32)arg0);
}

// Sets the volume applied to all sequences and cancels their fade outs.
void HuAudSeqMasterVolSet(s8 arg0) {
    HuSndMusMasterVolSet(arg0);
    D_800A1906_main &= ~8;
}

// Sets the main music tempo in beats per minute.
void HuAudSeqTempoSet(s16 arg0) {
    HuSndMusTempoSet(D_800CDBC8_main, arg0);
}

// Returns the main music tempo in beats per minute.
s16 HuAudSeqTempoGet(void) {
    return HuSndMusTempoGet(D_800CDBC8_main);
}

// Plays a sound effect. Returns the channel it got.
s16 HuAudFXPlay(s16 seId) {
    if (D_800A1902_main == 0) {
        return 0;
    }
    if (seId == 0) {
        return 0;
    }
    return HuSndSePlay(seId);
}

// Sets one channel's volume and remembers it.
void HuAudFXVolSet(s16 arg0, s8 arg1) {
    D_800CE218_main[arg0] = arg1;
    HuSndSeVolSet(arg0, arg1);
}

// Fades out and stops every sound effect channel over arg0 frames.
void HuAudFXFadeOutAll(s16 arg0) {
    s32 i;

    if (D_800D6A40_main != 0) {
        for (i = 0; i < D_800A1910_main; i++) {
            HuAudFXFadeOut(i, arg0);
        }
    }
}

// Sets every channel's volume.
void HuAudFXVolSetAll(s8 arg0) {
    s32 i;

    for (i = 0; i < D_800A1910_main; i++) {
        D_800CE218_main[i] = arg0;
    }
    HuSndSeMasterVolSet(arg0);
}

// Changes the pitch of a channel.
void HuAudFXPitchSet(s32 seNo, s32 pitch) {
    HuSndSePitchSet(seNo, pitch);
}

// Plays a character's voice version of a sound (ids follow the base id in character order).
s16 CharFXPlay(s16 seId, u8 charNo) {
    if (D_800A1902_main == 0) {
        return 0;
    }
    if (seId == 0) {
        return 0;
    }
    return HuSndSePlay(seId + charNo + 1);
}

// Plays a sound on the channels reserved for player arg1.
s32 HuAudFXPlayPlayer(s16 arg0, s16 arg1) {
    UnkAudStruct sp10;

    sp10.unk00 = 0x200;
    sp10.unk08 = arg1 + 1;
    return HuSndSePlayEx(arg0, &sp10);
}

// HuAudFXPlayPlayer, skipped when sound is disabled or the id is 0.
s16 HuAudFXPlayPlayerChecked(s16 arg0, s16 arg1) {
    if (D_800A1902_main == 0) {
        return 0;
    }
    if (arg0 == 0) {
        return 0;
    }
    return HuAudFXPlayPlayer(arg0, arg1);
}

// Plays player arg1's character voice on that player's channels.
s16 CharFXPlayPlayer(s16 arg0, s16 arg1) {
    if (D_800A1902_main == 0) {
        return 0;
    }
    if (arg0 == 0) {
        return 0;
    }
    return HuAudFXPlayPlayer(arg0 + GwPlayer[arg1].chr + 1, arg1);
}

// Stops one channel.
void HuAudFXStop(s32 seNo) {
    HuSndSeStop(seNo);
}

// Stops every channel.
void HuAudFXStopAll() {
    HuSndSeStop(-1);
}

// Stops the channel playing sound arg0. Returns the channel, or -1.
s16 HuAudFXStopId(s16 arg0) {
    s16 ret = HuSndSeChanFind(arg0);

    if (ret != -1) {
        HuSndSeStop(ret);
    }
    return ret;
}

// Sets the pan of every channel.
void HuAudFXPanSetAll(s16 arg0) {
    HuSndSePanSet(-1, arg0);
}

// Sets the pan of one channel.
void HuAudFXPanSet(s16 arg0, s16 arg1) {
    HuSndSePanSet(arg0, arg1);
}

// Updates the music status bits from the two sequence slots and fills D_800B23D0_main with -1.
void HuAudStateRefresh(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        D_800B23D0_main[i] = -1;
    }
    switch (HuSndMusStateGet(D_800CDBC8_main)) {
        case 0:
            D_800A1906_main |= 1;
            D_800A1906_main &= ~2;
            break;
        case 1:
            break;
        case 2:
            break;
    }
    switch (HuSndMusStateGet(D_800D037E_main)) {
        case 0:
            D_800A1906_main |= 0x10;
            D_800A1906_main &= ~(0x20 | 0x80);
            break;
        case 1:
            break;
        case 2:
            break;
    }
}

// Starts fading one channel out over arg1 frames; it is stopped at the end.
// The fade itself runs in HuAudFadeProc.
void HuAudFXFadeOut(s16 arg0, s16 arg1) {
    UnkStruct_800D6A40_5C *p;

    if (D_800D6A40_main != NULL && HuSndSeStateGet(arg0) != 0) {
        p = D_800D6A40_main->unk5C;
        p->unk10[arg0] |= 1;
        p->unk00[arg0] = D_800CE218_main[arg0];
        p->unk04[arg0] = D_800CE218_main[arg0] / (f32)arg1;
    }
}

// Fades every channel to silence over arg0 frames without stopping it.
void HuAudFXPauseAll(s16 arg0) {
    UnkStruct_800D6A40_5C *p;
    s32 i;

    if (D_800D6A40_main != NULL) {
        p = D_800D6A40_main->unk5C;
        for (i = 0; i < D_800A1910_main; i++) {
            p->unk10[i] |= 6;
            if (p->unk10[i] & 1) {
                p->unk08[i] = p->unk00[i];
                p->unk0C[i] = p->unk00[i] / arg0;
            } else {
                p->unk08[i] = D_800CE218_main[i];
                p->unk0C[i] = D_800CE218_main[i] / (f32)arg0;
            }
        }
    }
}

// Cancels HuAudFXPauseAll and restores the channel volumes.
void HuAudFXResumeAll(void) {
    UnkStruct_800D6A40_5C *p;
    s32 i;
    s16 vol;

    if (D_800D6A40_main != NULL) {
        p = D_800D6A40_main->unk5C;
        for (i = 0; i < D_800A1910_main; i++) {
            p->unk10[i] &= ~6;
            if (p->unk10[i] & 1) {
                vol = p->unk00[i];
            } else {
                vol = D_800CE218_main[i];
            }
            HuSndSeVolSet(i, vol);
        }
    }
}

// Copies each controller's stick position and button state, so the whole frame sees the same input.
void HuPadStateCopy(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800D6A4C_main[i] = D_800CBB6E_main[i];
        D_800D123C_main[i] = D_800D20A1_main[i];
        D_800CCF7C_main[i] = D_800CDA7C_main[i];
        D_800CDD5C_main[i] = D_800D5558_main[i];
        D_800CB9A4_main[i] = D_800D1244_main[i];
    }
}

// Rumbles a human player's controller. CPU players are skipped.
void omVibrate(s16 player, s16 duration, s16 off, s16 on) {
    if (!(GwPlayer[player].stat & PLAYER_IS_CPU)) {
        RepeatVibrator(GwPlayer[player].pad, duration, off, on);
    }
}

s32 func_8004B2C0_main() {
    return 0;
}

// Sets up the sound system with the music and sound banks, in stereo or mono.
void HuAudInit(void) {
    str800D5298 *temp;

    HuSndConfigCopy(&D_800D5298_main);
    temp = &D_800D5298_main;
    temp->unk28 = 1; //?
    D_800D5298_main.unk8 = audio_mbf0_ROM_START;
    D_800D5298_main.unkC = audio_sbf0_ROM_START;
    HuSndConfigSet(&D_800D5298_main);
    if (!(D_800D09A8_main & 1)) {
        HuSndMonoSet(0);
    } else {
        HuSndMonoSet(1);
    }
}
