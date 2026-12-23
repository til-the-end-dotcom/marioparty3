// The game's own layer over the sound library: the main and second music sequences, sound effects
// and character voices, fades and pauses, plus copying of pad input and rumble. Start with
// HuAudInit (setup), HuAudSeqPlay and HuAudFXPlay. The fades run in HuAudFadeProc.

#include "game/audio.h"
#include "game/vibrator.h"
#include "common.h" // TODO: remove.

typedef struct {
    /* 0x00 */ s32 flags;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ s32 group;
    /* 0x0C */ char unk0C[0x1D];
} SfxPlayParams; // Size unknown (min: 0x29, max: 0x30)

void HuSndConfigSet(str800D5298 *);
s32 HuSndMusStart(s32);
s32 HuSndSePlay(s32);
s32 HuSndSePlayEx(s16, SfxPlayParams *);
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
    /* 0x00 */ f32 *fxVol;
    /* 0x04 */ f32 *fxStep;
    /* 0x08 */ f32 *pauseVol;
    /* 0x0C */ f32 *pauseStep;
    /* 0x10 */ u8 *fxFlags;
    /* 0x14 */ s16 seqFadeF;
    /* 0x16 */ s16 subFadeF;
    /* 0x18 */ s16 seqFadeTime;
    /* 0x1A */ s16 subFadeTime;
    /* 0x1C */ f32 seqStep;
    /* 0x20 */ f32 subStep;
    /* 0x24 */ f32 seqFullVol;
    /* 0x28 */ f32 subFullVol;
    /* 0x2C */ f32 seqVol;
    /* 0x30 */ f32 subVol;
    /* 0x34 */ s16 resumeTime;
} AudFadeWork;

typedef struct {
    /* 0x00 */ char unk00[0x5C];
    /* 0x5C */ AudFadeWork *work;
} AudFadeObj;

extern AudFadeObj *D_800D6A40_main;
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
s32 HuSndSeStateGet(s16 channel);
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
        D_800D6A40_main->work->resumeTime = -1;
    }
    return D_800D037E_main;
}

// Fade the main music back in over the given frames once the second sequence has finished.
void HuAudSubSeqResumeSet(s32 frames) {
    if (D_800D6A40_main != NULL) {
        D_800D6A40_main->work->resumeTime = frames;
    }
}

// Fades the main music to silence over the given frames without stopping it (0 = at once).
void HuAudSeqVolFadeOut(s16 frames) {
    AudFadeWork *work;
    f32 vol;

    if (D_800D6A40_main != NULL) {
        work = D_800D6A40_main->work;
        vol = HuSndMusVolGet(D_800CDBC8_main);
        work->seqVol = vol;
        work->seqFullVol = vol;
        work->seqFadeTime = frames;
        if (frames == 0) {
            work->seqStep = -vol;
            work->seqVol = 0.0f;
            HuSndMusVolSet(D_800CDBC8_main, 0);
        } else {
            work->seqStep = -vol / frames;
            work->seqFadeF = 1;
        }
    }
}

// Fades the main music back to the volume it had before HuAudSeqVolFadeOut (0 = at once).
void HuAudSeqVolFadeIn(s16 frames) {
    AudFadeWork *work;

    if (D_800D6A40_main != NULL) {
        work = D_800D6A40_main->work;
        if (frames == 0) {
            work->seqVol = work->seqFullVol;
            HuSndMusVolSet(D_800CDBC8_main, work->seqFullVol);
        } else {
            if (frames < 0) {
                work->seqStep = -work->seqStep;
            } else {
                work->seqStep = work->seqFullVol / frames;
            }
            work->seqFadeF = 1;
        }
    }
}

// Same as HuAudSeqVolFadeOut for the second sequence.
void HuAudSubSeqVolFadeOut(s16 frames) {
    AudFadeWork *work;
    f32 vol;

    if (D_800D6A40_main != NULL) {
        work = D_800D6A40_main->work;
        vol = HuSndMusVolGet(D_800D037E_main);
        work->subVol = vol;
        work->subFullVol = vol;
        work->subFadeTime = frames;
        if (frames == 0) {
            work->subStep = -vol;
            work->subVol = 0.0f;
            HuSndMusVolSet(D_800D037E_main, 0);
        } else {
            work->subStep = -vol / frames;
            work->subFadeF = 1;
        }
    }
}

// Same as HuAudSeqVolFadeIn for the second sequence.
void HuAudSubSeqVolFadeIn(s16 frames) {
    AudFadeWork *work;

    if (D_800D6A40_main != NULL) {
        work = D_800D6A40_main->work;
        if (frames == 0) {
            work->subVol = work->subFullVol;
            HuSndMusVolSet(D_800D037E_main, work->subFullVol);
        } else {
            if (frames < 0) {
                work->subStep = -work->subStep;
            } else {
                work->subStep = work->subFullVol / frames;
            }
            work->subFadeF = 1;
        }
    }
}

// Starts the second sequence muted, remembering full volume so it can be faded in.
void HuAudSubSeqPlaySilent(s32 musId) {
    HuAudSubSeqPlay((s32)(s16)musId);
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
void HuAudSeqVolSet(s8 vol) {
    HuSndMusVolSet(D_800CDBC8_main, (s32)vol);
}

// Sets the volume applied to all sequences and cancels their fade outs.
void HuAudSeqMasterVolSet(s8 vol) {
    HuSndMusMasterVolSet(vol);
    D_800A1906_main &= ~8;
}

// Sets the main music tempo in beats per minute.
void HuAudSeqTempoSet(s16 bpm) {
    HuSndMusTempoSet(D_800CDBC8_main, bpm);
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
void HuAudFXVolSet(s16 channel, s8 vol) {
    D_800CE218_main[channel] = vol;
    HuSndSeVolSet(channel, vol);
}

// Fades out and stops every sound effect channel over the given frames.
void HuAudFXFadeOutAll(s16 frames) {
    s32 i;

    if (D_800D6A40_main != 0) {
        for (i = 0; i < D_800A1910_main; i++) {
            HuAudFXFadeOut(i, frames);
        }
    }
}

// Sets every channel's volume.
void HuAudFXVolSetAll(s8 vol) {
    s32 i;

    for (i = 0; i < D_800A1910_main; i++) {
        D_800CE218_main[i] = vol;
    }
    HuSndSeMasterVolSet(vol);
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

// Plays a sound on the channels reserved for a player.
s32 HuAudFXPlayPlayer(s16 seId, s16 player) {
    SfxPlayParams params;

    params.flags = 0x200;
    params.group = player + 1;
    return HuSndSePlayEx(seId, &params);
}

// HuAudFXPlayPlayer, skipped when sound is disabled or the id is 0.
s16 HuAudFXPlayPlayerChecked(s16 seId, s16 player) {
    if (D_800A1902_main == 0) {
        return 0;
    }
    if (seId == 0) {
        return 0;
    }
    return HuAudFXPlayPlayer(seId, player);
}

// Plays a player's character voice on that player's channels.
s16 CharFXPlayPlayer(s16 seId, s16 player) {
    if (D_800A1902_main == 0) {
        return 0;
    }
    if (seId == 0) {
        return 0;
    }
    return HuAudFXPlayPlayer(seId + GwPlayer[player].chr + 1, player);
}

// Stops one channel.
void HuAudFXStop(s32 seNo) {
    HuSndSeStop(seNo);
}

// Stops every channel.
void HuAudFXStopAll() {
    HuSndSeStop(-1);
}

// Stops the channel playing a sound. Returns the channel, or -1.
s16 HuAudFXStopId(s16 seId) {
    s16 channel = HuSndSeChanFind(seId);

    if (channel != -1) {
        HuSndSeStop(channel);
    }
    return channel;
}

// Sets the pan of every channel.
void HuAudFXPanSetAll(s16 pan) {
    HuSndSePanSet(-1, pan);
}

// Sets the pan of one channel.
void HuAudFXPanSet(s16 channel, s16 pan) {
    HuSndSePanSet(channel, pan);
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

// Starts fading one channel out over the given frames; it is stopped at the end.
// The fade itself runs in HuAudFadeProc.
void HuAudFXFadeOut(s16 channel, s16 frames) {
    AudFadeWork *work;

    if (D_800D6A40_main != NULL && HuSndSeStateGet(channel) != 0) {
        work = D_800D6A40_main->work;
        work->fxFlags[channel] |= 1;
        work->fxVol[channel] = D_800CE218_main[channel];
        work->fxStep[channel] = D_800CE218_main[channel] / (f32)frames;
    }
}

// Fades every channel to silence over the given frames without stopping it.
void HuAudFXPauseAll(s16 frames) {
    AudFadeWork *work;
    s32 i;

    if (D_800D6A40_main != NULL) {
        work = D_800D6A40_main->work;
        for (i = 0; i < D_800A1910_main; i++) {
            work->fxFlags[i] |= 6;
            if (work->fxFlags[i] & 1) {
                work->pauseVol[i] = work->fxVol[i];
                work->pauseStep[i] = work->fxVol[i] / frames;
            } else {
                work->pauseVol[i] = D_800CE218_main[i];
                work->pauseStep[i] = D_800CE218_main[i] / (f32)frames;
            }
        }
    }
}

// Cancels HuAudFXPauseAll and restores the channel volumes.
void HuAudFXResumeAll(void) {
    AudFadeWork *work;
    s32 i;
    s16 vol;

    if (D_800D6A40_main != NULL) {
        work = D_800D6A40_main->work;
        for (i = 0; i < D_800A1910_main; i++) {
            work->fxFlags[i] &= ~6;
            if (work->fxFlags[i] & 1) {
                vol = work->fxVol[i];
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

// Always returns 0.
s32 func_8004B2C0_main() {
    return 0;
}

// Sets up the sound system with the music and sound banks, in stereo or mono.
void HuAudInit(void) {
    str800D5298 *config;

    HuSndConfigCopy(&D_800D5298_main);
    config = &D_800D5298_main;
    config->unk28 = 1; //?
    D_800D5298_main.unk8 = audio_mbf0_ROM_START;
    D_800D5298_main.unkC = audio_sbf0_ROM_START;
    HuSndConfigSet(&D_800D5298_main);
    if (!(D_800D09A8_main & 1)) {
        HuSndMonoSet(0);
    } else {
        HuSndMonoSet(1);
    }
}
