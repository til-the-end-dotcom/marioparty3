// Sound: the music driver and the sound effect driver.
//
// Music (MusWork, D_800A97B8_main): songs come from the MBF0 file and play in slots, each with its
// own sequence player. Sound effects (D_800A97BC_main): sounds come from the SBF0 file and play on
// channels. Each effect is a small script of notes, waits and volume, pan and pitch changes.
//
// Both drivers work the same way: the game's calls queue commands, and a per-frame update runs
// them and then steps the slots or channels. Reverb presets come from the FXD0 data.

#include "common.h"

typedef struct OscNode {
    /* 0x00 */ struct OscNode *next;
} OscNode;

typedef struct OscBlock {
    /* 0x00 */ OscNode node;
    /* 0x04 */ char unk04[0x10];
} OscBlock; // size: 0x14

typedef struct {
    /* 0x00 */ ALSeqPlayer *seqp;
    /* 0x04 */ void *seqData;
    /* 0x08 */ u8 *bankData;
    /* 0x0C */ void *seq;
    /* 0x10 */ s32 seqSize;
    /* 0x14 */ s32 flags;
    /* 0x18 */ s16 loadedSong;
    /* 0x1A */ char unk1A[6];
    /* 0x20 */ s32 state;
    /* 0x24 */ char unk24[4];
    /* 0x28 */ s32 fadeTimer;
    /* 0x2C */ char unk2C[1];
    /* 0x2D */ s8 bankNo;
    /* 0x2E */ char unk2E[1];
    /* 0x2F */ s8 vol;
    /* 0x30 */ s8 waitSlot;
    /* 0x31 */ u8 resumeTime;
    /* 0x32 */ char unk32[2];
} MusSlot; // size: 0x34

typedef struct MusCmd {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 slot;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ s32 arg;
} MusCmd; // size: 0x8

typedef struct MusBankInfo {
    /* 0x00 */ s32 romAddr;
    /* 0x04 */ s32 size;
    /* 0x08 */ u8 *table;
    /* 0x0C */ char unk0C[4];
} MusBankInfo; // size: 0x10

// An entry of the song table read from the MBF0 file.
typedef struct MusSong {
    /* 0x00 */ u8 slotType;
    /* 0x01 */ u8 vol;
    /* 0x02 */ u8 instBank;
    /* 0x03 */ s8 bankNo;
    /* 0x04 */ char resumeTime[4];
    /* 0x08 */ s32 romAddr;
    /* 0x0C */ s32 size;
} MusSong; // size: 0x10

typedef struct {
    /* 0x00 */ MusSlot *slots;
    /* 0x04 */ MusSong *songs;
    /* 0x08 */ MusBankInfo *banks;
    /* 0x0C */ struct OscBlock *oscPool;
    /* 0x10 */ OscNode *freeOsc; // free list
    /* 0x14 */ union {
        s32 word;
        struct {
            s16 lockF;
            s16 updatingF;
        } half;
    } lock;
    /* 0x18 */ s8 slotNum;
    /* 0x19 */ s8 busyNum;
    /* 0x1A */ s8 masterVol;
    /* 0x1B */ s8 fileVol;
    /* 0x1C */ s16 songNum;
    /* 0x1E */ s16 cmdNum;
    /* 0x20 */ MusCmd cmds[64];
} MusWork;

extern MusWork *D_800A97B8_main;
extern str800D5298 D_800A9740_main;
extern s32 D_800A9730_main;
extern OSMesgQueue D_800A9718_main;
extern OSPiHandle *D_800A97A8_main;
extern OSMesg D_800A9650_main[];
extern u8 D_800CB8AC_main;
typedef struct {
    /* 0x00 */ char unk00[0x14];
    /* 0x14 */ u16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s8 unk24;
    /* 0x25 */ s8 unk25;
    /* 0x26 */ s16 unk26;
} UnkAudioConfig;
extern s32 D_800A975C_main;
typedef struct MusPlayParams {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 slot;
    /* 0x08 */ s32 jingle;
    /* 0x0C */ s32 vol;
    /* 0x10 */ s32 fadeIn;
} MusPlayParams;
s32 HuSndMusStartEx(s32, MusPlayParams *);
typedef struct {
    /* 0x00 */ s32 script;
    /* 0x04 */ s32 unk04;
} UnkAudioGroupEntry;

typedef struct {
    /* 0x00 */ s8 partNum;
    /* 0x01 */ char unk01[0xB];
    /* 0x0C */ UnkAudioGroupEntry parts[1];
} UnkAudioGroup;
typedef struct {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s32 sampleNum;
    /* 0x08 */ s32 sampleTblRom;
    /* 0x0C */ s32 sampleTblSize;
    /* 0x10 */ char unk10[4];
    /* 0x14 */ s32 waveRom;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ s32 soundNum;
    /* 0x20 */ s32 soundTblOfs;
    /* 0x24 */ s32 soundTblSize;
    /* 0x28 */ s32 envNum;
    /* 0x2C */ s32 envTblOfs;
    /* 0x30 */ s32 envTblSize;
} UnkAudioTblHeader;
void HuSndSeVoicesStop(void);
void HuSndMusPlayersKill(void);
void HuAudMgrStop(str800D5298 *);
str800D5298 *HuSndConfigGet(void);
void HuSndMusWorkClear(void);
void HuSndSeWorkClear(void);
void n_alSeqpDelete(ALSeqPlayer *);
void n_alSndpDelete(void);
s32 n_alSndpGetState(void);
s32 HuSndConfigSet(str800D5298 *);
s32 HuSndError(s32, s32);
void HuSndMusCmdPush(s32, s32, s32);

typedef struct {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 channel;
    /* 0x08 */ s32 group;
    /* 0x0C */ s32 vol;
    /* 0x10 */ s32 pitch;
    /* 0x14 */ s32 pan;
    /* 0x18 */ s32 fxMix;
    /* 0x1C */ s32 angle;
    /* 0x20 */ f32 distance;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
} UnkAudioPlayParams;

s32 HuSndSePlayEx(s32, UnkAudioPlayParams *);
void HuSndSeChanSetup(s32 soundNo, s32 channel, u8 priority, UnkAudioPlayParams *params);

// Takes settings from a sound bank header, except those the game has already set itself (flag bits).
void HuSndHeaderConfigApply(UnkAudioConfig *cfg, s32 base) {
    str800D5298 *p = &D_800A9740_main;

    if (!(p->unk0 & 0x10)) {
        D_800A975C_main = cfg->unk14;
    }
    if (!(p->unk0 & 0x20)) {
        p->unks1C24[1] = cfg->unk16;
    }
    if (!(p->unk0 & 0x40)) {
        p->unks1C24[2] = cfg->unk18;
    }
    if (!(p->unk0 & 0x80)) {
        p->unk28 = cfg->unk1A;
    }
    if (!(p->unk0 & 0x200)) {
        p->unks3040[0] = cfg->unk20;
    }
    if (!(p->unk0 & 0x400)) {
        p->unks3040[1] = cfg->unk24;
    }
    if (!(p->unk0 & 0x800)) {
        p->unks3040[2] = cfg->unk22;
    }
    if (!(p->unk0 & 0x1000)) {
        p->unks3040[3] = cfg->unk25;
    }
    if (!(p->unk0 & 0x8000)) {
        p->unks4858[0] = cfg->unk26;
    }
    if (!(p->unk0 & 0x100)) {
        p->unk2C = 0;
        if (cfg->unk1C != 0) {
            p->unk2C = base + cfg->unk1C;
        }
    }
}

extern s16 D_800A97B0_main;
extern s16 D_800A97B4_main;
void *HuSndAlloc(s32 size);
void HuSndRomRead(s32 dstAddr, s32 srcAddr, s32 len, s32 chunk);

// Sets up the reverb settings, from a custom block or a numbered preset in the FXD0 data.
s32 HuSndFxParamLoad(void) {
    str800D5298 *p = &D_800A9740_main;
    s32 *buf = (s32 *)D_800A9740_main.unk6C;
    s32 src;
    s32 tmp;
    s32 size;
    s32 n;

    D_800A9740_main.unk70 = D_800A9740_main.unk74 = 0;
    p->unk4 &= ~3;
    if (p->unk10 != NULL) {
        HuSndRomRead((s32)buf, (s32)p->unk10, 0x10, 0);
        if (buf[0] == 0x46584430) {
            p->unk70 = ((u16 *)buf)[3];
        }
    }
    if (p->unk0 & 0x100) {
        if (p->unk2C != 0) {
            p->unk4 |= 3;
            return 0;
        }
    } else if (p->unk2C != 0) {
        src = p->unk2C;
        p->unk4 |= 1;
        goto load;
    }
    if (D_800A97B0_main == 0 || p->unk28 == 0) {
        return 0;
    }
    if (D_800A97B0_main < (n = p->unk28)) {
        HuSndError(0, 0x20);
        return 1;
    }
    src = (s32)((u8 *)p->unk10 + ((n - 1) * 0x208 + 0x10));
    p->unk4 |= 2;
load:
    HuSndRomRead((s32)buf, src, 4, 0);
    D_800A97B4_main = buf[0] >> 16;
    buf[0] = ((u8 *)buf)[3];
    tmp = buf[0] << 5;
    size = tmp | 8;
    if ((p->unk2C = (s32)HuSndAlloc(size)) == 0) {
        return 2;
    }
    HuSndRomRead(p->unk2C, src, size, 0);
    ((s32 *)p->unk2C)[0] = ((u8 *)p->unk2C)[3];
    return 0;
}


// Creates the DMA queue, clears the configuration and initializes the sound system.
void HuSndSysInit(str800D5298 *config) {
    osCreateMesgQueue(&D_800A9718_main, D_800A9650_main, 0x32);
    bzero(&D_800A9740_main, 0x6C);
    D_800A9740_main.unk40 = 1;
    D_800A9740_main.unk44 = 60;
    D_800CB8AC_main = 0;
    HuSndConfigSet(config);
}

typedef struct {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 mbfRom;
    /* 0x0C */ s32 sbfRom;
    /* 0x10 */ s32 fxdRom;
    /* 0x14 */ s32 heapAddr;
    /* 0x18 */ s32 heapSize;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s32 unk48;
    /* 0x4C */ s32 seqVoiceNum;
    /* 0x50 */ s32 seqEventNum;
    /* 0x54 */ s32 channelNum;
    /* 0x58 */ s32 sfxEventNum;
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ s32 unk60;
    /* 0x64 */ s32 unk64;
    /* 0x68 */ OSPiHandle *piHandle;
} SoundSetup;

typedef struct {
    /* 0x00 */ s32 magic;
    /* 0x04 */ s32 count;
    /* 0x08 */ char unk08[8];
    /* 0x10 */ s16 voiceNum;
    /* 0x12 */ s16 eventNum;
    /* 0x14 */ char unk14[0x14];
    /* 0x28 */ s8 vol;
} SoundFileHeader;

extern SoundFileHeader *D_800A97AC_main;
s32 HuSndMusInit(void *setup, ALHeap *heap, s32 songNum, s32 fileVol);
s32 HuSndSeInit(void *config, void *heap, s32 soundNum, s8 fileVol);
s32 HuSndFxParamLoad(void);
s32 HuAudMgrInit(void *config, ALHeap *heap);
void HuAudMgrStart(str800D5298 *config);

// Merges the caller's configuration (only the fields its flags name), reads the MBF0 (music) and
// SBF0 (sound effect) headers and initializes the drivers. Returns 0 or an error code.
s32 HuSndConfigSet(str800D5298 *config) {
    SoundSetup *in = (SoundSetup *)config;
    s32 mbfCount = 0;
    s32 sbfCount = 0;
    SoundSetup *work = (SoundSetup *)&D_800A9740_main;
    SoundFileHeader *header;
    s32 mbfVol;
    s32 sbfVol;
    s32 ret;
    s32 tmp;

    if ((s32)in->flags < 0) {
        work->flags = 0;
        in->flags &= 0x7FFFFFFF;
    }
    if (in->flags & 0x40000000) {
        work->flags &= ~0x184;
        in->flags &= ~0x40000000;
    }
    if (in->flags & 8) {
        work->heapAddr = in->heapAddr;
        work->heapSize = in->heapSize;
    }
    if (work->heapAddr == 0 || work->heapSize == 0) {
        return 1;
    }
    alHeapInit(&D_800A9730_main, (void *)work->heapAddr, work->heapSize);
    if (in->flags & 0x800000) {
        work->piHandle = in->piHandle;
    } else if (!(work->flags & 0x800000)) {
        work->piHandle = osCartRomInit();
    }
    header = HuSndAlloc(0x40);
    D_800A97AC_main = header;
    if (header == NULL) {
        return 2;
    }
    if (in->flags & 1) {
        if ((work->mbfRom = in->mbfRom) != 0) {
            work->flags = 0;
        }
    }
    if (in->flags & 2) {
        work->sbfRom = in->sbfRom;
        if (!(in->flags & 1)) {
            if (work->sbfRom != 0) {
                work->flags = 0;
            }
        }
    }
    if (work->mbfRom == 0 && work->sbfRom == 0) {
        return 3;
    }
    if (work->sbfRom != 0) {
        HuSndRomRead((s32)header, work->sbfRom, 0x40, 0);
        if (header->magic == 0x53424630) {
            if (work->mbfRom == 0) {
                HuSndHeaderConfigApply((UnkAudioConfig *)header, work->sbfRom);
            }
            if (!(work->flags & 0x40000)) {
                work->channelNum = header->voiceNum;
            }
            if (!(work->flags & 0x80000)) {
                work->sfxEventNum = header->eventNum;
            }
            sbfVol = header->vol;
            sbfCount = header->count;
        }
    }
    if (work->mbfRom != 0) {
        HuSndRomRead((s32)header, work->mbfRom, 0x40, 0);
        if (header->magic == 0x4D424630) {
            HuSndHeaderConfigApply((UnkAudioConfig *)header, work->mbfRom);
            if (!(work->flags & 0x10000)) {
                work->seqVoiceNum = header->voiceNum;
            }
            if (!(work->flags & 0x20000)) {
                work->seqEventNum = header->eventNum;
            }
            mbfVol = header->vol;
            mbfCount = header->count;
        }
    }
    if (in->flags & 4) {
        work->fxdRom = in->fxdRom;
    }
    if (in->flags & 0x10) {
        work->unk1C = in->unk1C;
    }
    if (in->flags & 0x20) {
        work->unk20 = in->unk20;
    }
    if (in->flags & 0x40) {
        work->unk24 = in->unk24;
    }
    if (in->flags & 0x80) {
        work->unk28 = in->unk28;
    }
    if (in->flags & 0x100) {
        work->unk2C = in->unk2C;
    }
    if (in->flags & 0x200) {
        work->unk30 = in->unk30;
    }
    if (in->flags & 0x400) {
        work->unk34 = in->unk34;
    }
    if (in->flags & 0x800) {
        work->unk38 = in->unk38;
    }
    if (in->flags & 0x1000) {
        work->unk3C = in->unk3C;
    }
    if (in->flags & 0x2000) {
        work->unk40 = in->unk40;
    }
    if (in->flags & 0x4000) {
        work->unk44 = in->unk44;
    }
    if (in->flags & 0x8000) {
        work->unk48 = in->unk48;
    }
    if (in->flags & 0x10000) {
        work->seqVoiceNum = in->seqVoiceNum;
    }
    if (in->flags & 0x20000) {
        work->seqEventNum = in->seqEventNum;
    }
    if (in->flags & 0x40000) {
        work->channelNum = in->channelNum;
    }
    if (in->flags & 0x80000) {
        work->sfxEventNum = in->sfxEventNum;
    }
    if (in->flags & 0x100000) {
        work->unk5C = in->unk5C;
    }
    if (in->flags & 0x200000) {
        work->unk60 = in->unk60;
    }
    if (in->flags & 0x400000) {
        work->unk64 = in->unk64;
    }
    work->flags |= in->flags;
    if ((in->flags & 0x100) && in->unk2C == 0) {
        work->flags &= ~0x100;
    }
    if ((ret = HuSndFxParamLoad()) != 0) {
        return ret + 100;
    }
    if ((ret = HuAudMgrInit(work, (ALHeap *)&D_800A9730_main)) != 0) {
        return ret + 200;
    }
    if ((ret = HuSndMusInit(&D_800A9740_main, (ALHeap *)&D_800A9730_main, mbfCount, mbfVol)) != 0) {
        return ret + 300;
    }
    if ((ret = HuSndSeInit(&D_800A9740_main, &D_800A9730_main, sbfCount, sbfVol)) != 0) {
        return ret + 400;
    }
    HuSndError(100, 0);
    HuAudMgrStart((str800D5298 *)work);
    return 0;
}


typedef struct {
    /* 0x00 */ s8 cmdType;   // cmdType
    /* 0x01 */ s8 voiceSlot; // voiceSlot
    /* 0x04 */ union {
        s32 i;
        f32 f;
    } cmdArg;
} AudioCmd; // size: 0x8

typedef struct {
    /* 0x00 */ s32 value;
    /* 0x04 */ s32 startNo;
} UnkAudioLink;

typedef struct {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 state;
    /* 0x08 */ char unk08[4];
    /* 0x0C */ s16 voiceId;
    /* 0x0E */ s16 soundNo;
    /* 0x10 */ s32 startNo;
    /* 0x14 */ char unk14[4];
    /* 0x18 */ s16 pitch;
    /* 0x1A */ s8 vol;
    /* 0x1B */ s8 pan;
    /* 0x1C */ s8 fxMix;
    /* 0x1D */ s8 priority;
    /* 0x1E */ s8 partNo;
    /* 0x1F */ s8 linkNum;
    /* 0x20 */ UnkAudioLink links[16];
    /* 0xA0 */ char unkA0[4];
    /* 0xA4 */ f32 unkA4;
    /* 0xA8 */ f32 unkA8;
    /* 0xAC */ char unkAC[0x50];
} SfxChannel; // size: 0xFC

typedef struct {
    /* 0x00 */ void *sndp;
    /* 0x04 */ u8 *samples;
    /* 0x08 */ SfxChannel *channels;
    /* 0x0C */ u8 **soundTbl;
    /* 0x10 */ s32 *envTbl;
    /* 0x14 */ s32 channelNum;
    /* 0x18 */ s32 busyNum;
    /* 0x1C */ s32 startCount;
    /* 0x20 */ s32 fadeStep;
    /* 0x24 */ s32 fadeTimer; // fade frames (>0 out, <0 in)
    /* 0x28 */ s16 soundNum;
    /* 0x2A */ s16 defPitch;
    /* 0x2C */ s8 defVol;
    /* 0x2D */ s8 defPan;
    /* 0x2E */ s8 defFxMix;
    /* 0x2F */ s8 masterVol;
    /* 0x30 */ s8 fileVol;
    /* 0x31 */ s8 fadeVol;
    /* 0x32 */ s8 pauseVol;
    /* 0x33 */ char unk33[1];
    /* 0x34 */ s16 lockF;
    /* 0x36 */ s16 updatingF;
    /* 0x38 */ s32 cmdNum; // commands queued this frame (wraps at 0x80)
    /* 0x3C */ AudioCmd cmds[0x80]; // ring buffer of commands
    /* 0x43C */ f32 nearDist;
    /* 0x440 */ f32 farDist;
    /* 0x444 */ f32 panNearDist;
    /* 0x448 */ f32 panRange;
    /* 0x44C */ s16 listenerAngle;
    /* 0x44E */ s16 unk44E;
    /* 0x450 */ f32 unk450;
    /* 0x454 */ f32 unk454;
} SfxWork;

extern SfxWork *D_800A97BC_main;
SfxWork *HuSndSeWorkGet(void);
MusWork *HuSndMusWorkGet(void);

// Shuts the sound system down. Returns 1 if music or effects are still playing.
s32 HuSndClose(void) {
    MusWork *seq = HuSndMusWorkGet();
    SfxWork *audio;

    if (seq != NULL && seq->busyNum != 0) {
        return 1;
    }
    audio = HuSndSeWorkGet();
    if (audio != NULL) {
        if (audio->busyNum != 0) {
            return 1;
        }
        HuSndSeVoicesStop();
    }
    if (seq != NULL) {
        HuSndMusPlayersKill();
    }
    HuAudMgrStop(HuSndConfigGet());
    if (seq != NULL) {
        HuSndMusWorkClear();
    }
    if (audio != NULL) {
        HuSndSeWorkClear();
    }
    return 0;
}

// Returns the sound configuration.
str800D5298 *HuSndConfigGet(void) {
    return &D_800A9740_main;
}

// Copies the sound configuration out.
void HuSndConfigCopy(str800D5298 *dst) {
    bcopy(HuSndConfigGet(), dst, 0x6C);
}

// Returns the number of reverb presets read from the FXD0 data.
s16 HuSndFxPresetNumGet(void) {
    return HuSndConfigGet()->unk70;
}

// Returns the constant 0x660104.
s32 HuSndVersionGet(void) {
    return 0x660104;
}

// Always returns 0.
s32 func_80000F08_main(s32 unused) {
    return 0;
}

// Returns a configuration value set by func_8000110C_main.
s16 func_80000F10_main(void) {
    return HuSndConfigGet()->unk72;
}

// Sets mono (1) or stereo (0) and marks every effect channel to redo its pan.
void HuSndMonoSet(u32 mono) {
    SfxWork *audio;
    s32 i;

    D_800CB8AC_main = mono & 1;
    audio = HuSndSeWorkGet();
    if (audio != NULL) {
        for (i = 0; i < audio->channelNum; i++) {
            if (audio->channels[i].flags & 3) {
                audio->channels[i].flags |= 0x20;
            } else {
                audio->channels[i].flags |= 0x8000;
            }
        }
    }
}

// Returns a configuration value of unknown use (only ever cleared here).
s16 func_80000FC4_main(void) {
    return HuSndConfigGet()->unk74;
}

// Reads from cartridge into RAM, in chunks of `chunk` bytes (0 = all at once), and waits for each.
void HuSndRomRead(s32 dstAddr, s32 srcAddr, s32 len, s32 chunk) {
    OSIoMesg mb;
    s32 n;
    s32 dev = srcAddr;
    s32 dram = dstAddr;
    s32 size = len;

    if (chunk == 0) {
        chunk = size;
    }
    chunk += chunk & 1;
    while (size != 0) {
        n = size;
        if (chunk < size) {
            n = chunk;
        }
        mb.hdr.pri = OS_MESG_PRI_NORMAL;
        mb.hdr.retQueue = &D_800A9718_main;
        mb.dramAddr = (void *)dram;
        mb.devAddr = dev;
        mb.size = n;
        osInvalDCache((void *)dram, n);
        osEPiStartDma(D_800A97A8_main, &mb, OS_READ);
        osRecvMesg(&D_800A9718_main, NULL, OS_MESG_BLOCK);
        dev += n;
        size -= n;
        dram += n;
    }
}

// Allocates from the sound heap.
void *HuSndAlloc(s32 size) {
    void *p = alHeapDBAlloc(0, 0, &D_800A9730_main, 1, size);

    if (p == NULL) {
        HuSndError(0, 1);
    }
    return p;
}

// Stores a configuration value returned by func_80000F10_main.
void func_8000110C_main(s16 value) {
    HuSndConfigGet()->unk72 = value;
}

// Error report hook. Does nothing and returns 0.
s32 HuSndError(s32 unused0, s32 unused1) {
    return 0;
}

// Converts a 0-127 volume to the sequence player's 16-bit scale.
s16 HuSndVolConvert(s32 vol) {
    if (vol <= 0) {
        return 0;
    }
    return (vol << 8) | 0xFF;
}

// Gives a music slot an instrument bank, copying it from another slot if one already has it.
void HuSndMusBankLoad(MusSlot *slot, s8 bank, s32 chunk) {
    MusBankInfo *info;
    MusSlot *entry;
    s32 i;

    if (slot->bankNo != bank) {
        info = &D_800A97B8_main->banks[bank];
        for (i = 0; i < D_800A97B8_main->slotNum; i++) {
            entry = &D_800A97B8_main->slots[i];
            if (entry->bankNo == bank) {
                bcopy(entry->bankData, slot->bankData, info->size);
                slot->bankNo = bank;
                return;
            }
        }
        HuSndRomRead((s32)slot->bankData, info->romAddr, info->size, chunk);
        alBnkfNew((ALBankFile *)slot->bankData, info->table);
        slot->bankNo = bank;
    }
}

typedef struct UnkStruct_8000124C {
    /* 0x00 */ ALSeqPlayer *seqp;
    /* 0x04 */ s32 seqData;
    /* 0x08 */ char unk8[4];
    /* 0x0C */ ALSeq *seq;
    /* 0x10 */ char unk10[8];
    /* 0x18 */ s16 loadedSong;
    /* 0x1A */ s16 song;
} UnkStruct_8000124C;

void HuSndRomRead(s32, s32, s32, s32);
void n_alCSeqNew(ALSeq *, s32);

// Loads the requested song into a slot, if it is not already there, and gives it to the player.
void HuSndMusSeqLoad(UnkStruct_8000124C *slot) {
    MusSong *song;

    if (slot->loadedSong != slot->song) {
        slot->loadedSong = slot->song;
        song = &D_800A97B8_main->songs[slot->song];
        HuSndRomRead(slot->seqData, song->romAddr, song->size, 0x4000);
    }
    n_alCSeqNew(slot->seq, slot->seqData);
    alSeqpSetSeq(slot->seqp, slot->seq);
}

typedef struct {
    /* 0x00 */ char unk00[0x2C];
    /* 0x2C */ s8 fadeVol;
    /* 0x2D */ s8 unk2D;
    /* 0x2E */ s8 songVol;
    /* 0x2F */ s8 vol;
} UnkStruct_800012C4;

// Combines the song, slot, fade and master volumes.
s32 HuSndMusVolCalc(UnkStruct_800012C4 *slot) {
    return D_800A97B8_main->fileVol * slot->vol * slot->songVol * slot->fadeVol / 2048383 * D_800A97B8_main->masterVol / 127;
}

typedef struct UnkStruct_80001348 {
    /* 0x00 */ ALSeqPlayer *seqp;
    /* 0x04 */ char unk04[0x10];
    /* 0x14 */ s32 flags;
    /* 0x18 */ char unk18[8];
    /* 0x20 */ s32 state;
    /* 0x24 */ s32 fadeStep;
    /* 0x28 */ s32 fadeTimer;
    /* 0x2C */ s8 fadeVol;
} UnkStruct_80001348;

// Resumes a paused slot, fading in over the given frames. Ignored while attribute 0x40 is set.
void HuSndMusSlotResume(UnkStruct_80001348 *slot, s32 frames) {
    s32 flags = slot->flags;

    if (!(flags & 0x40)) {
        slot->flags = flags & ~8;
        if (!(flags & 1)) {
            if (frames != 0 && slot->fadeTimer <= 0) {
                slot->fadeTimer = (frames > 0) ? -frames : -1;
                slot->fadeStep = 0x7F000000 / -slot->fadeTimer;
                slot->fadeVol = 0;
                alSeqpSetVol(slot->seqp, 0);
            }
            slot->flags |= 0x10;
        }
    }
}

typedef struct UnkSeqTrack1408 {
    /* 0x00 */ ALSeqPlayer *seqp;
    /* 0x04 */ char unk04[0x10];
    /* 0x14 */ s32 flags;
    /* 0x18 */ char unk18[2];
    /* 0x1A */ s16 song;
    /* 0x1C */ char unk1C[4];
    /* 0x20 */ s32 state;
    /* 0x24 */ s32 fadeStep;
    /* 0x28 */ s32 fadeTimer;
    /* 0x2C */ s8 fadeVol;
    /* 0x2D */ char unk2D[2];
    /* 0x2F */ s8 vol;
    /* 0x30 */ u8 unk30;
    /* 0x31 */ u8 unk31;
    /* 0x32 */ s8 unk32;
} UnkSeqTrack1408; // size: 0x34

typedef struct UnkSeqCmd1408 {
    /* 0x00 */ s8 type;
    /* 0x01 */ s8 slot;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ union {
        s32 i;
        struct {
            s16 hi;
            s16 lo;
        } s;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } arg;
} UnkSeqCmd1408; // size: 0x8

// Runs the music commands queued since the last frame.
void HuSndMusCmdExec(void) {
    UnkSeqCmd1408 *msg;
    UnkSeqTrack1408 *e;
    s32 i;
    s32 n;

    for (n = 0; n < D_800A97B8_main->cmdNum; n++) {
        msg = (UnkSeqCmd1408 *)&D_800A97B8_main->cmds[n];
        e = (UnkSeqTrack1408 *)&D_800A97B8_main->slots[msg->slot];
        switch (msg->type) {
            case 0:
                e->flags |= 2;
                break;
            case 1:
                e->flags = (e->flags & ~0x18) | 1;
                e->song = msg->arg.s.lo;
                e->unk32 = 0;
                break;
            case 2:
                e->vol = msg->arg.b.b3;
                if (e->flags & 3) {
                    e->flags |= 4;
                } else {
                    alSeqpSetVol(e->seqp, HuSndVolConvert(HuSndMusVolCalc((UnkStruct_800012C4 *)e)));
                }
                break;
            case 3:
                for (i = 0; i < D_800A97B8_main->slotNum; i++) {
                    e = (UnkSeqTrack1408 *)&D_800A97B8_main->slots[i];
                    e->vol = msg->arg.b.b3;
                    if (e->flags & 3) {
                        e->flags |= 4;
                    } else {
                        alSeqpSetVol(e->seqp, HuSndVolConvert(HuSndMusVolCalc((UnkStruct_800012C4 *)e)));
                    }
                }
                break;
            case 4:
                D_800A97B8_main->masterVol = msg->arg.b.b3;
                for (i = 0; i < D_800A97B8_main->slotNum; i++) {
                    e = (UnkSeqTrack1408 *)&D_800A97B8_main->slots[i];
                    e->fadeTimer = 0;
                    e->fadeVol = 0x7F;
                    alSeqpSetVol(e->seqp, HuSndVolConvert(HuSndMusVolCalc((UnkStruct_800012C4 *)e)));
                }
                break;
            case 6:
                if (!(e->flags & 1)) {
                    alSeqpStop(e->seqp);
                    e->state = 1;
                }
                e->flags = 0;
                break;
            case 7:
                for (i = 0; i < D_800A97B8_main->slotNum; i++) {
                    e = (UnkSeqTrack1408 *)&D_800A97B8_main->slots[i];
                    if (!(e->flags & 1)) {
                        alSeqpStop(e->seqp);
                        e->state = 1;
                    }
                    e->flags = 0;
                }
                break;
            case 8:
                e->fadeTimer = (msg->arg.i > 0) ? msg->arg.i : 1;
                e->fadeStep = 0x7F000000 / e->fadeTimer;
                e->fadeVol = 0x7F;
                break;
            case 9:
                for (i = 0; i < D_800A97B8_main->slotNum; i++) {
                    e = (UnkSeqTrack1408 *)&D_800A97B8_main->slots[i];
                    if (e->state >= 3) {
                        e->fadeTimer = (msg->arg.i > 0) ? msg->arg.i : 1;
                        e->fadeStep = 0x7F000000 / e->fadeTimer;
                        e->fadeVol = 0x7F;
                    }
                }
                break;
            case 10:
                if (!(e->flags & 1)) {
                    alSeqpStop(e->seqp);
                }
                e->flags = (e->flags | 8) & ~0x10;
                break;
            case 11:
                for (i = 0; i < D_800A97B8_main->slotNum; i++) {
                    e = (UnkSeqTrack1408 *)&D_800A97B8_main->slots[i];
                    if (!(e->flags & 1)) {
                        alSeqpStop(e->seqp);
                    }
                    e->flags = (e->flags | 8) & ~0x10;
                }
                break;
            case 12:
                HuSndMusSlotResume((UnkStruct_80001348 *)e, msg->arg.i);
                break;
            case 13:
                for (i = 0; i < D_800A97B8_main->slotNum; i++) {
                    e = (UnkSeqTrack1408 *)&D_800A97B8_main->slots[i];
                    if (e->flags & 8) {
                        HuSndMusSlotResume((UnkStruct_80001348 *)e, msg->arg.i);
                    }
                }
                break;
            case 14:
                if (msg->arg.i != 0) {
                    e->fadeTimer = (msg->arg.i > 0) ? -msg->arg.i : -1;
                    e->fadeStep = 0x7F000000 / -e->fadeTimer;
                    e->fadeVol = 0;
                    if (e->flags & 3) {
                        e->flags |= 0x20;
                    } else {
                        alSeqpSetVol(e->seqp, 0);
                    }
                }
                break;
            case 15:
                e->flags = (e->flags & ~0x18) | 1;
                e->song = msg->arg.s.lo;
                e->unk32 = 1;
                for (i = 0; i < D_800A97B8_main->slotNum; i++) {
                    if (i != msg->slot) {
                        e = (UnkSeqTrack1408 *)&D_800A97B8_main->slots[i];
                        if (e->state >= 2) {
                            if (e->state == 4) {
                                alSeqpStop(e->seqp);
                            }
                            e->flags = (e->flags | 8) & ~0x10;
                            e->fadeTimer = 0;
                            e->unk30 = msg->slot;
                            e->unk31 = D_800A97B8_main->songs[e->song].resumeTime[0];
                            e->flags |= 0x40;
                        }
                    }
                }
                break;
        }
    }
    D_800A97B8_main->cmdNum = 0;
}


typedef struct UnkStruct_80001ADC {
    /* 0x00 */ ALCSPlayer *seqp;
    /* 0x04 */ char unk04[0x18];
    /* 0x1C */ s32 playerState;
    /* 0x20 */ s32 state;
} UnkStruct_80001ADC;

// Updates a slot's state from its sequence player.
void HuSndMusStateUpdate(UnkStruct_80001ADC *slot) {
    s32 state = alCSPGetState(slot->seqp);

    slot->playerState = state;
    switch (state) {
        case 1:
            if (slot->state != 1) {
                slot->state = 4;
            }
            break;
        case 2:
            slot->state = 1;
            break;
        default:
            slot->state = 0;
            break;
    }
}

typedef struct {
    /* 0x00 */ ALSeqPlayer *seqp;
    /* 0x04 */ char unk04[0x10];
    /* 0x14 */ s32 flags;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ s32 playerState;
    /* 0x20 */ s32 state;
} UnkStruct_80001B44;

// Applies a slot's pause and resume flags.
void HuSndMusPlayUpdate(UnkStruct_80001B44 *slot) {
    if (slot->playerState < 3) {
        if (slot->playerState > 0) {
            if (slot->flags & 0x10) {
                slot->state = 4;
            }
            if (slot->flags & 8) {
                slot->state = 2;
            }
            return;
        }
    }
    if (slot->flags & 8) {
        slot->state = 2;
    }
    if (slot->flags & 0x10) {
        alSeqpPlay(slot->seqp);
        slot->flags &= ~0x10;
        slot->state = 4;
    }
}

typedef struct UnkStruct_80001BEC {
    /* 0x00 */ ALSeqPlayer *seqp;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ ALBankFile *bankFile;
    /* 0x0C */ char unk0C[8];
    /* 0x14 */ s32 flags;
    /* 0x18 */ char unk18[2];
    /* 0x1A */ s16 song;
    /* 0x1C */ s32 playerState;
    /* 0x20 */ s32 state;
    /* 0x24 */ char unk24[4];
    /* 0x28 */ s32 fadeTimer;
    /* 0x2C */ s8 fadeVol;
    /* 0x2D */ char unk2D[1];
    /* 0x2E */ s8 songVol;
    /* 0x2F */ s8 vol;
} UnkStruct_80001BEC;

// Starts a requested song. A slot that is still playing is stopped first.
void HuSndMusStartUpdate(UnkStruct_80001BEC *slot) {
    MusSong *song;
    s32 vol;
    s32 flags;

    if (slot->flags & 1) {
        slot->state = 3;
        if (slot->playerState == 1) {
            alSeqpStop(slot->seqp);
        } else if (slot->playerState != 2) {
            song = &D_800A97B8_main->songs[slot->song];
            HuSndMusBankLoad((MusSlot *)slot, song->bankNo, 0x4000);
            alSeqpSetBank(slot->seqp, slot->bankFile->bankArray[song->instBank]);
            HuSndMusSeqLoad((UnkStruct_8000124C *)slot);
            slot->songVol = song->vol;
            if (!(slot->flags & 4)) {
                slot->vol = 0x7F;
            }
            if (!(slot->flags & 0x20)) {
                slot->fadeVol = 0x7F;
                slot->fadeTimer = 0;
                vol = HuSndMusVolCalc((UnkStruct_800012C4 *)slot);
            } else {
                vol = 0;
            }
            alSeqpSetVol(slot->seqp, HuSndVolConvert(vol));
            flags = slot->flags;
            slot->flags = flags & ~0x67;
            if (!(flags & 8)) {
                alSeqpPlay(slot->seqp);
                slot->state = 4;
            }
        }
    }
}

// Steps a slot's fade. The player is stopped when a fade out reaches the end.
void HuSndMusFadeUpdate(UnkStruct_80001348 *slot) {
    s32 vol;

    if (slot->fadeTimer > 0) {
        slot->fadeTimer--;
        if (slot->fadeTimer != 0) {
            vol = (slot->fadeStep * slot->fadeTimer) >> 24;
            if (vol != slot->fadeVol) {
                slot->fadeVol = vol;
                alSeqpSetVol(slot->seqp, HuSndVolConvert(HuSndMusVolCalc((UnkStruct_800012C4 *)slot)));
            }
        } else {
            alSeqpStop(slot->seqp);
            slot->state = 1;
        }
    }
    if (slot->fadeTimer < 0) {
        slot->fadeTimer++;
        if (slot->fadeTimer != 0) {
            vol = 0x7F - ((-slot->fadeTimer * slot->fadeStep) >> 24);
        } else {
            vol = 0x7F;
        }
        if (vol != slot->fadeVol) {
            slot->fadeVol = vol;
            alSeqpSetVol(slot->seqp, HuSndVolConvert(HuSndMusVolCalc((UnkStruct_800012C4 *)slot)));
        }
    }
}

typedef struct UnkSeqInitCfg {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ s32 mbfRom;
    /* 0x0C */ char unk0C[0x40];
    /* 0x4C */ s32 seqVoiceNum;
    /* 0x50 */ s32 seqEventNum;
} UnkSeqInitCfg;

void n_alCSPNew(ALSeqPlayer *seqp, ALSeqpConfig *config);
ALMicroTime HuSndOscInit(void **oscState, f32 *initVal, u8 type, u8 rate, u8 depth, u8 delay);
ALMicroTime HuSndOscUpdate(void *oscState, f32 *updateVal);
void HuSndOscStop(OscNode *node);

// Loads the song and bank tables from the MBF0 file and creates one sequence player per slot.
s32 HuSndMusInit(void *setup, ALHeap *heap, s32 songNum, s32 fileVol) {
    UnkSeqInitCfg *cfg = setup;
    s32 rom;
    s32 sizes[5];
    ALSeqpConfig config;
    MusSlot *e;
    MusSong *b;
    MusBankInfo *info;
    OscNode *node;
    u8 *buf;
    s32 i;
    s32 nbanks;
    s32 nslots;
    s32 maxSize;
    s32 tmp;

    if (songNum == 0) {
        D_800A97B8_main = NULL;
        return 0;
    }
    D_800A97B8_main = HuSndAlloc(sizeof(MusWork));
    if (D_800A97B8_main == NULL) {
        return 1;
    }
    bzero(sizes, sizeof(sizes));
    tmp = songNum * sizeof(MusSong);
    D_800A97B8_main->songs = HuSndAlloc(tmp);
    if (D_800A97B8_main->songs == NULL) {
        return 2;
    }
    rom = cfg->mbfRom + 0x40;
    HuSndRomRead((s32)D_800A97B8_main->songs, rom, tmp, 0);
    nbanks = 0;
    nslots = 0;
    for (i = 0; i < songNum; i++) {
        b = &D_800A97B8_main->songs[i];
        if (b->romAddr != 0 && b->size != 0) {
            b->romAddr += cfg->mbfRom;
            tmp = b->slotType & 0xF;
            if (nslots < tmp) {
                nslots = tmp;
            }
            if (sizes[tmp] < b->size) {
                sizes[tmp] = b->size;
            }
            if (nbanks < b->bankNo) {
                nbanks = b->bankNo;
            }
        }
    }
    nbanks++;
    nslots++;
    tmp = nbanks * sizeof(MusBankInfo);
    D_800A97B8_main->banks = HuSndAlloc(tmp);
    if (D_800A97B8_main->banks == NULL) {
        return 3;
    }
    rom = cfg->mbfRom + 0x40 + songNum * sizeof(MusSong);
    HuSndRomRead((s32)D_800A97B8_main->banks, rom, tmp, 0);
    maxSize = 0;
    for (i = 0; i < nbanks; i++) {
        info = &D_800A97B8_main->banks[i];
        info->romAddr += cfg->mbfRom;
        info->table += cfg->mbfRom;
        if (maxSize < info->size) {
            maxSize = info->size;
        }
    }
    if (nbanks == 1) {
        buf = HuSndAlloc(maxSize);
        if (buf == NULL) {
            return 4;
        }
        HuSndRomRead((s32)buf, info->romAddr, info->size, 0);
        alBnkfNew((ALBankFile *)buf, info->table);
    } else {
        buf = NULL;
    }
    config.maxVoices = cfg->seqVoiceNum;
    config.maxEvents = cfg->seqEventNum;
    config.maxChannels = 16;
    config.debugFlags = 0;
    config.heap = heap;
    config.initOsc = HuSndOscInit;
    config.updateOsc = HuSndOscUpdate;
    config.stopOsc = HuSndOscStop;
    D_800A97B8_main->slots = HuSndAlloc(nslots * sizeof(MusSlot));
    if (D_800A97B8_main->slots == NULL) {
        return 5;
    }
    for (i = 0; i < nslots; i++) {
        e = &D_800A97B8_main->slots[i];
        e->flags = 0;
        e->state = 0;
        e->fadeTimer = 0;
        e->loadedSong = -1;
        e->seqp = HuSndAlloc(0x7C);
        if (e->seqp == NULL) {
            return 6;
        }
        n_alCSPNew(e->seqp, &config);
        e->seq = HuSndAlloc(0xF8);
        if (e->seq == NULL) {
            return 7;
        }
        if (sizes[i] & 1) {
            sizes[i]++;
        }
        e->seqData = HuSndAlloc(sizes[i]);
        if (e->seqData == NULL) {
            return 8;
        }
        e->seqSize = sizes[i];
        if (buf != NULL) {
            e->bankData = buf;
            e->bankNo = 0;
        } else {
            e->bankData = HuSndAlloc(maxSize);
            if (e->bankData == NULL) {
                return 9;
            }
            e->bankNo = -1;
            D_800A97B8_main->slotNum = i;
            HuSndMusBankLoad(e, 0, 0);
        }
    }
    tmp = nslots * cfg->seqVoiceNum;
    D_800A97B8_main->oscPool = HuSndAlloc(tmp * sizeof(OscBlock));
    if (D_800A97B8_main->oscPool == NULL) {
        return 10;
    }
    node = D_800A97B8_main->freeOsc = (OscNode *)D_800A97B8_main->oscPool;
    tmp--;
    for (i = 0; i < tmp; i++) {
        node->next = (OscNode *)&D_800A97B8_main->oscPool[i + 1];
        node = node->next;
    }
    node->next = NULL;
    D_800A97B8_main->slotNum = nslots;
    D_800A97B8_main->songNum = songNum;
    D_800A97B8_main->fileVol = fileVol;
    D_800A97B8_main->masterVol = 0x7F;
    D_800A97B8_main->cmdNum = 0;
    D_800A97B8_main->lock.half.lockF = 0;
    D_800A97B8_main->lock.half.updatingF = 0;
    return 0;
}

// Queues a music command for the sound update.
void HuSndMusCmdPush(s32 slot, s32 type, s32 arg) {
    s32 mask = osSetIntMask(1);
    MusCmd *msg = &D_800A97B8_main->cmds[D_800A97B8_main->cmdNum];

    msg->type = type;
    msg->slot = slot;
    msg->arg = arg;
    if (++D_800A97B8_main->cmdNum >= 64) {
        HuSndError(0, 0x100);
        D_800A97B8_main->cmdNum = 0;
    }
    osSetIntMask(mask);
}

void HuSndMusCmdExec(void);

// Per-frame music update: commands, then state, start, pause and fade for each slot.
void HuSndMusUpdate(void) {
    MusSlot *e;
    s32 i;

    if (D_800A97B8_main != NULL && D_800A97B8_main->lock.word == 0) {
        D_800A97B8_main->lock.half.updatingF = 1;
        HuSndMusCmdExec();
        D_800A97B8_main->busyNum = 0;
        for (i = 0; i < D_800A97B8_main->slotNum; i++) {
            e = &D_800A97B8_main->slots[i];
            HuSndMusStateUpdate((UnkStruct_80001ADC *)e);
            HuSndMusStartUpdate((UnkStruct_80001BEC *)e);
            HuSndMusPlayUpdate((UnkStruct_80001B44 *)e);
            if ((e->flags & 0x40) && D_800A97B8_main->slots[e->waitSlot].state < 2) {
                e->flags &= ~0x40;
                HuSndMusSlotResume((UnkStruct_80001348 *)e, e->resumeTime * 10);
            }
            if (e->state >= 2) {
                D_800A97B8_main->busyNum++;
            }
            if (e->state >= 3) {
                HuSndMusFadeUpdate((UnkStruct_80001348 *)e);
            }
        }
        D_800A97B8_main->lock.half.updatingF = 0;
    }
}

// Stops and deletes every sequence player.
void HuSndMusPlayersKill(void) {
    MusSlot *entry;
    s32 i;

    if (D_800A97B8_main != NULL) {
        for (i = 0; i < D_800A97B8_main->slotNum; i++) {
            entry = &D_800A97B8_main->slots[i];
            alSeqpStop(entry->seqp);
            n_alSeqpDelete(entry->seqp);
        }
    }
}

// Returns the music driver's work area.
MusWork *HuSndMusWorkGet(void) {
    return D_800A97B8_main;
}

// Forgets the music driver's work area.
void HuSndMusWorkClear(void) {
    D_800A97B8_main = NULL;
}

typedef struct MusOsc {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ u8 type;
    /* 0x05 */ u8 phase;
    /* 0x06 */ u16 period;
    /* 0x08 */ u16 count;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ union {
        struct {
            u8 depth;
            u8 center;
            u8 alt;
        } b;
        f32 f;
        s32 i;
    } a;
    /* 0x10 */ union {
        f32 f;
        s32 i;
    } b;
} MusOsc;

f32 HuSndOscDepthCents(u8 depth);

// Starts a vibrato or tremolo oscillator for the sequence player.
ALMicroTime HuSndOscInit(void **oscState, f32 *initVal, u8 type, u8 rate, u8 depth, u8 delay) {
    OscNode *node;
    MusOsc *osc;
    ALMicroTime deltaTime = 0;
    s32 amount;

    node = D_800A97B8_main->freeOsc;
    if (node != NULL) {
        osc = (MusOsc *)node;
        D_800A97B8_main->freeOsc = node->next;
        osc->type = type;
        *oscState = osc;
        deltaTime = delay << 14;
        switch (type) {
            case 1:
                osc->count = 0;
                osc->period = 259 - rate;
                osc->a.b.depth = depth >> 1;
                osc->a.b.center = 127 - osc->a.b.depth;
                *initVal = osc->a.b.center;
                break;
            case 2:
                osc->count = osc->period = 256 - rate;
                osc->phase = 0;
                osc->a.b.alt = 127 - depth;
                osc->a.b.depth = osc->a.b.center = 127;
                *initVal = 127.0f;
                break;
            case 3:
                osc->period = 256 - rate;
                osc->count = 0;
                osc->a.b.center = depth;
                osc->a.b.depth = 127;
                *initVal = 127.0f;
                break;
            case 4:
                osc->period = 256 - rate;
                osc->count = 0;
                osc->a.b.center = depth;
                osc->a.b.depth = 127 - depth;
                *initVal = osc->a.b.depth;
                break;
            case 5:
                osc->count = 0;
                osc->period = (259 - rate) / 4;
                osc->a.b.depth = depth >> 1;
                osc->a.b.center = 127 - osc->a.b.depth;
                osc->phase = 0;
                *initVal = osc->a.b.center;
                break;
            case 6:
            case 7:
                osc->count = 0;
                osc->period = 259 - rate;
                osc->a.b.depth = depth >> 1;
                osc->a.b.center = 127;
                *initVal = 127.0f;
                break;
            case 8:
            case 9:
                osc->count = 0;
                osc->period = (259 - rate) / 4;
                osc->a.b.depth = depth >> 1;
                osc->a.b.center = 127;
                osc->phase = 0;
                *initVal = osc->a.b.center;
                break;
            case 0x80:
            case 0x8A:
                osc->a.f = HuSndOscDepthCents(depth);
                osc->count = 0;
                osc->period = 259 - rate;
                *initVal = 1.0f;
                break;
            case 0x81:
                osc->count = osc->period = 256 - rate;
                osc->phase = 0;
                amount = HuSndOscDepthCents(depth);
                osc->a.f = alCents2Ratio(-amount);
                *initVal = osc->b.f = alCents2Ratio(amount);
                break;
            case 0x82:
                osc->count = osc->period = 256 - rate;
                amount = HuSndOscDepthCents(depth);
                osc->a.i = amount;
                osc->b.i = amount * 2;
                *initVal = alCents2Ratio(osc->a.i);
                break;
            case 0x83:
                osc->count = osc->period = 256 - rate;
                amount = HuSndOscDepthCents(depth);
                osc->a.i = -amount;
                osc->b.i = amount * 2;
                *initVal = alCents2Ratio(osc->a.i);
                break;
            case 0x84:
                osc->a.f = HuSndOscDepthCents(depth);
                osc->phase = 0;
                osc->count = 0;
                osc->period = (259 - rate) / 4;
                *initVal = 1.0f;
                break;
            case 0x85:
                osc->count = osc->period = 256 - rate;
                osc->phase = 0;
                amount = HuSndOscDepthCents(depth);
                osc->a.f = alCents2Ratio(-amount);
                osc->b.f = alCents2Ratio(amount);
                *initVal = 1.0f;
                break;
            case 0x86:
                osc->count = osc->period = 256 - rate;
                osc->phase = 1;
                amount = HuSndOscDepthCents(depth);
                osc->a.f = alCents2Ratio(-amount);
                osc->b.f = alCents2Ratio(amount);
                *initVal = 1.0f;
                break;
            case 0x87:
                osc->period = 256 - rate;
                osc->count = 0;
                amount = HuSndOscDepthCents(depth);
                osc->a.i = amount;
                osc->b.i = amount * 2;
                *initVal = 1.0f;
                break;
            case 0x88:
                osc->period = 256 - rate;
                osc->count = 0;
                amount = HuSndOscDepthCents(depth);
                osc->a.i = -amount;
                osc->b.i = amount * 2;
                *initVal = 1.0f;
                break;
            case 0x89:
                osc->a.f = HuSndOscDepthCents(depth);
                osc->phase = 2;
                osc->count = 0;
                osc->period = (259 - rate) / 4;
                *initVal = 1.0f;
                break;
            default:
                deltaTime = 0xFF << 14;
                break;
        }
    }
    return deltaTime;
}


f32 sinf(f32);

// Advances an oscillator and returns the time until its next update.
ALMicroTime HuSndOscUpdate(void *oscState, f32 *out) {
    MusOsc *osc = oscState;
    f32 t;
    s32 delta = 16000;

    switch (osc->type) {
        case 1:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
            }
            t = sinf((f32)osc->count / (f32)osc->period * 6.2831855f) * osc->a.b.depth;
            *out = osc->a.b.center + t;
            break;
        case 2:
            if (osc->phase == 0) {
                *out = osc->a.b.alt;
                osc->phase = 1;
            } else {
                *out = osc->a.b.center;
                osc->phase = 0;
            }
            delta *= osc->period;
            break;
        case 3:
            osc->count++;
            if (osc->count > osc->period) {
                osc->count = 0;
            }
            t = (f32)osc->count / (f32)osc->period * osc->a.b.center;
            *out = osc->a.b.depth - t;
            break;
        case 4:
            osc->count++;
            if (osc->count > osc->period) {
                osc->count = 0;
            }
            t = (f32)osc->count / (f32)osc->period * osc->a.b.center;
            *out = osc->a.b.depth + t;
            break;
        case 5:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
                osc->phase = (osc->phase + 1) & 3;
            }
            t = (f32)osc->count / (f32)osc->period;
            switch (osc->phase) {
                case 0:
                    t = t * osc->a.b.depth;
                    break;
                case 1:
                    t = (1.0f - t) * osc->a.b.depth;
                    break;
                case 2:
                    t = -t * osc->a.b.depth;
                    break;
                case 3:
                    t = (t - 1.0f) * osc->a.b.depth;
                    break;
            }
            *out = osc->a.b.center + t;
            break;
        case 6:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
            }
            t = sinf((f32)osc->count / (f32)osc->period * 3.1415927f) * osc->a.b.depth;
            if (t < 0.0f) {
                *out = osc->a.b.center + t;
            } else {
                *out = osc->a.b.center - t;
            }
            break;
        case 7:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
            }
            t = sinf((f32)osc->count / (f32)osc->period * 3.1415927f) * osc->a.b.depth;
            if (t < 0.0f) {
                *out = osc->a.b.center - t;
            } else {
                *out = osc->a.b.center + t;
            }
            break;
        case 8:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
                osc->phase = (osc->phase + 1) & 1;
            }
            t = (f32)osc->count / (f32)osc->period;
            switch (osc->phase) {
                case 0:
                    t = -t * osc->a.b.depth;
                    break;
                case 1:
                    t = (t - 1.0f) * osc->a.b.depth;
                    break;
            }
            *out = osc->a.b.center + t;
            break;
        case 9:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
                osc->phase = (osc->phase + 1) & 1;
            }
            t = (f32)osc->count / (f32)osc->period;
            switch (osc->phase) {
                case 0:
                    t = t * osc->a.b.depth;
                    break;
                case 1:
                    t = (1.0f - t) * osc->a.b.depth;
                    break;
            }
            *out = osc->a.b.center + t;
            break;
        case 0x80:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
            }
            t = sinf((f32)osc->count / (f32)osc->period * 6.2831855f) * osc->a.f;
            *out = alCents2Ratio(t);
            break;
        case 0x81:
        case 0x85:
        case 0x86:
            if (osc->phase == 0) {
                osc->phase = 1;
                *out = osc->a.f;
            } else {
                osc->phase = 0;
                *out = osc->b.f;
            }
            delta *= osc->period;
            break;
        case 0x82:
        case 0x87:
            osc->count++;
            if (osc->count > osc->period) {
                osc->count = 0;
            }
            t = (f32)osc->count / (f32)osc->period * (f32)osc->b.i;
            t = (f32)osc->a.i - t;
            *out = alCents2Ratio(t);
            break;
        case 0x83:
        case 0x88:
            osc->count++;
            if (osc->count > osc->period) {
                osc->count = 0;
            }
            t = (f32)osc->count / (f32)osc->period * (f32)osc->b.i;
            t = t + (f32)osc->a.i;
            *out = alCents2Ratio(t);
            break;
        case 0x84:
        case 0x89:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
                osc->phase = (osc->phase + 1) & 3;
            }
            t = (f32)osc->count / (f32)osc->period;
            switch (osc->phase) {
                case 0:
                    t = osc->a.f * t;
                    break;
                case 1:
                    t = 1.0f - t;
                    t = osc->a.f * t;
                    break;
                case 2:
                    t = -t;
                    t = osc->a.f * t;
                    break;
                case 3:
                    t = t - 1.0f;
                    t = osc->a.f * t;
                    break;
            }
            *out = alCents2Ratio(t);
            break;
        case 0x8A:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
            }
            t = sinf((f32)osc->count / (f32)osc->period * 6.2831855f) * -osc->a.f;
            *out = alCents2Ratio(t);
            break;
    }
    return delta;
}


// Returns an oscillator to the free list.
void HuSndOscStop(OscNode *node) {
    node->next = D_800A97B8_main->freeOsc;
    D_800A97B8_main->freeOsc = node;
}

// Converts an oscillator depth value to an amount in cents.
f32 HuSndOscDepthCents(u8 depth) {
    f32 base = 1.0309929847717285f;
    f32 result = 1.0f;

    while (depth != 0) {
        if (depth & 1) {
            result *= base;
        }
        depth >>= 1;
        base *= base;
    }
    return result;
}

// Starts a song in its default slot.
s32 HuSndMusStart(s32 songNo) {
    return HuSndMusStartEx(songNo, 0);
}

// Starts a song with optional slot, volume and fade-in. Returns the slot, or -1.
s32 HuSndMusStartEx(s32 songNo, MusPlayParams *params) {
    MusWork *seq = HuSndMusWorkGet();
    MusSlot *entry;
    s32 slot;
    s32 cmd;

    if (seq == NULL) {
        return 0;
    }
    if (songNo >= seq->songNum) {
        return -1;
    }
    slot = seq->songs[songNo].slotType & 0xF;
    cmd = (seq->songs[songNo].slotType & 0xF0) ? 0xF : 1;
    entry = &seq->slots[slot];
    if (params != NULL) {
        if (params->flags & 1) {
            slot = params->slot;
            if (slot >= seq->slotNum) {
                return -1;
            }
            entry = &seq->slots[slot];
        }
        if (params->flags & 2) {
            cmd = params->jingle ? 0xF : 1;
        }
        HuSndMusCmdPush(slot, 0, 0);
        if (params->flags & 4) {
            entry->vol = params->vol;
            HuSndMusCmdPush(slot, 2, params->vol);
        }
        if (params->flags & 8) {
            HuSndMusCmdPush(slot, 0xE, params->fadeIn);
        }
    }
    if (seq->songs[songNo].size > entry->seqSize) {
        return -1;
    }
    seq->lock.half.lockF = 1;
    HuSndMusCmdPush(slot, cmd, songNo);
    entry->state = 3;
    seq->lock.half.lockF = 0;
    return slot;
}

// Returns a slot's state (0 idle, 1 stopping, 2 paused, 3 starting, 4 playing).
s32 HuSndMusStateGet(s32 slotNo) {
    MusWork *seq = HuSndMusWorkGet();

    if (seq == NULL) {
        return 0;
    }
    return seq->slots[slotNo].state;
}

// Returns the number of songs.
s16 HuSndMusNumGet(void) {
    MusWork *seq = HuSndMusWorkGet();

    if (seq == NULL) {
        return 0;
    }
    return seq->songNum;
}

// Returns the song loaded in a slot.
s16 HuSndMusSlotSongGet(s32 slotNo) {
    MusWork *seq = HuSndMusWorkGet();

    if (seq == NULL) {
        return 0;
    }
    return seq->slots[slotNo].loadedSong;
}

// Returns the number of music slots.
s8 HuSndMusSlotNumGet(void) {
    MusWork *seq = HuSndMusWorkGet();

    if (seq == NULL) {
        return 0;
    }
    return seq->slotNum;
}

// Returns how many slots are busy.
s8 HuSndMusBusyNumGet(void) {
    MusWork *seq = HuSndMusWorkGet();

    if (seq == NULL) {
        return 0;
    }
    return seq->busyNum;
}

// Stops a slot, or all of them if slot is negative.
void HuSndMusStop(s32 slot) {
    MusWork *seq;
    MusSlot *e;
    s32 i;

    seq = HuSndMusWorkGet();
    if (seq != NULL) {
        if (slot < 0) {
            HuSndMusCmdPush(0, 7, 0);
            seq->lock.half.lockF = 1;
            for (i = 0; i < seq->slotNum; i++) {
                e = &seq->slots[i];
                if (e->state >= 2) {
                    e->state = 1;
                }
            }
        } else {
            e = &seq->slots[slot];
            if (e->state < 2) {
                return;
            }
            seq->lock.half.lockF = 1;
            HuSndMusCmdPush(slot, 6, 0);
            e->state = 1;
        }
        seq->lock.half.lockF = 0;
    }
}

// Sets a slot's volume (all slots if negative).
void HuSndMusVolSet(s32 slotNo, s32 vol) {
    MusWork *seq = HuSndMusWorkGet();
    MusSlot *entry;
    s32 i;

    if (seq != NULL) {
        if (slotNo < 0) {
            HuSndMusCmdPush(0, 3, vol);
            for (i = 0; i < seq->slotNum; i++) {
                entry = &seq->slots[i];
                if (entry->state >= 2) {
                    entry->vol = vol;
                }
            }
        } else {
            seq->slots[slotNo].vol = vol;
            HuSndMusCmdPush(slotNo, 2, vol);
        }
    }
}

// Returns a slot's volume.
s32 HuSndMusVolGet(s32 slotNo) {
    MusWork *seq = HuSndMusWorkGet();

    if (seq == NULL) {
        return 0;
    }
    return seq->slots[slotNo].vol;
}

// Sets the volume applied to all slots and cancels their fades.
void HuSndMusMasterVolSet(s32 vol) {
    if (HuSndMusWorkGet() != 0) {
        HuSndMusCmdPush(0, 4, vol);
    }
}

// Sets a slot's tempo in beats per minute.
void HuSndMusTempoSet(s32 slotNo, s32 bpm) {
    MusWork *seq = HuSndMusWorkGet();
    f32 tempo;

    if (seq != NULL) {
        if (bpm <= 0) {
            bpm = 1;
        }
        tempo = 60.0f / bpm * 1000.0f * 1000.0f;
        alSeqpSetTempo(seq->slots[slotNo].seqp, tempo);
    }
}

// Returns a playing slot's tempo in beats per minute, else 0.
s32 HuSndMusTempoGet(s32 slotNo) {
    MusWork *seq = HuSndMusWorkGet();
    MusSlot *entry;
    s32 tempo;

    if (seq == NULL) {
        return 0;
    }
    entry = &seq->slots[slotNo];
    if (entry->state != 4) {
        return 0;
    }
    tempo = alCSPGetTempo((ALCSPlayer *)entry->seqp);
    if (tempo != 0) {
        tempo = 60.0f / (tempo / 1000000.0f);
    }
    return tempo;
}

// Fades a slot (or all) out over the given frames and stops it.
void HuSndMusFadeOut(s32 slotNo, s32 frames) {
    MusWork *seq = HuSndMusWorkGet();

    if (seq != NULL) {
        if (slotNo < 0) {
            HuSndMusCmdPush(0, 9, frames);
        } else if (seq->slots[slotNo].state >= 3) {
            HuSndMusCmdPush(slotNo, 8, frames);
        }
    }
}

// Returns a slot's remaining fade frames.
s32 HuSndMusFadeTimeGet(s32 slotNo) {
    MusWork *seq = HuSndMusWorkGet();

    if (seq == NULL) {
        return 0;
    }
    return seq->slots[slotNo].fadeTimer;
}

// Pauses a slot, or all of them if slot is negative.
void HuSndMusPause(s32 slot) {
    MusWork *seq;
    MusSlot *e;
    s32 i;

    seq = HuSndMusWorkGet();
    if (seq == NULL) {
        return;
    }
    if (slot < 0) {
        HuSndMusCmdPush(0, 11, 0);
        seq->lock.half.lockF = 1;
        for (i = 0; i < seq->slotNum; i++) {
            e = &seq->slots[i];
            if (e->state >= 3) {
                e->state = 2;
            }
        }
    } else {
        e = &seq->slots[slot];
        if (e->state < 3) {
            return;
        }
        seq->lock.half.lockF = 1;
        HuSndMusCmdPush(slot, 10, 0);
        e->state = 2;
    }
    seq->lock.half.lockF = 0;
}

// Resumes a paused slot (or all), fading in over the given frames.
void HuSndMusResume(s32 slotNo, s32 frames) {
    MusWork *seq = HuSndMusWorkGet();
    MusSlot *e;

    if (seq != NULL) {
        if (slotNo < 0) {
            HuSndMusCmdPush(0, 13, frames);
        } else {
            e = &seq->slots[slotNo];
            if (e->state == 2) {
                HuSndMusCmdPush(slotNo, 12, frames);
            }
        }
    }
}

typedef struct UnkChlInfo {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 program;
    /* 0x08 */ s32 vol;
    /* 0x0C */ s32 pan;
    /* 0x10 */ s32 fxMix;
} UnkChlInfo;

// Reads a MIDI channel's program, volume, pan and reverb amount while a song plays.
void HuSndMusChanInfoGet(s32 slotNo, s32 chan, UnkChlInfo *info) {
    MusWork *seq = HuSndMusWorkGet();
    MusSlot *entry;

    if (seq != NULL) {
        entry = &seq->slots[slotNo];
        if (entry->state == 4) {
            info->program = alCSPGetChlProgram((ALCSPlayer *)entry->seqp, chan);
            info->vol = alCSPGetChlVol((ALCSPlayer *)entry->seqp, chan);
            info->pan = alCSPGetChlPan((ALCSPlayer *)entry->seqp, chan);
            info->fxMix = alCSPGetChlFXMix((ALCSPlayer *)entry->seqp, chan);
        }
    }
}

typedef struct SfxWave {
    /* 0x00 */ s32 base;
    /* 0x04 */ char unk04[5];
    /* 0x09 */ u8 loadedF;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ s32 loop;
    /* 0x10 */ s32 book;
} SfxWave;

typedef struct SfxSample {
    /* 0x00 */ u8 *envelope;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ u8 *wavetable;
    /* 0x0C */ char unk0C[2];
    /* 0x0E */ u8 loadedF;
    /* 0x0F */ char unk0F[1];
} SfxSample; // size: 0x10

// Loads the sound effect sample table and turns its offsets into pointers.
s32 HuSndSeSampleTblLoad(s32 base, UnkAudioTblHeader *hdr) {
    SfxSample *snd;
    SfxWave *wave;
    s32 i;

    if ((D_800A97BC_main->samples = HuSndAlloc(hdr->sampleTblSize)) == NULL) {
        return 1;
    }
    hdr->sampleTblRom += base;
    HuSndRomRead((s32)D_800A97BC_main->samples, hdr->sampleTblRom, hdr->sampleTblSize, 0);
    hdr->waveRom += base;
    for (i = 0; i < hdr->sampleNum; i++) {
        snd = &((SfxSample *)D_800A97BC_main->samples)[i];
        if (snd->loadedF == 0) {
            snd->loadedF = 1;
            snd->envelope += (s32)D_800A97BC_main->samples;
            wave = (SfxWave *)(snd->wavetable += (s32)D_800A97BC_main->samples);
            if (wave->loadedF == 0) {
                wave->loadedF = 1;
                wave->base += hdr->waveRom;
                wave->book += (s32)D_800A97BC_main->samples;
                if (wave->loop != 0) {
                    wave->loop += (s32)D_800A97BC_main->samples;
                }
            }
        }
    }
    return 0;
}

// Loads the table that describes each sound effect.
s32 HuSndSeTblLoad(u8 *base, UnkAudioTblHeader *hdr) {
    UnkAudioGroup *grp;
    s32 i;
    s32 j;
    u8 *src;

    if ((D_800A97BC_main->soundTbl = HuSndAlloc(hdr->soundTblSize)) == NULL) {
        return 1;
    }
    src = base + hdr->soundTblOfs;
    HuSndRomRead((s32)D_800A97BC_main->soundTbl, (s32)src, hdr->soundTblSize, 0);
    for (i = 0; i < hdr->soundNum; i++) {
        if (D_800A97BC_main->soundTbl[i] != NULL) {
            grp = (UnkAudioGroup *)(D_800A97BC_main->soundTbl[i] += (s32)D_800A97BC_main->soundTbl);
            for (j = 0; j < grp->partNum; j++) {
                grp->parts[j].script += (s32)D_800A97BC_main->soundTbl;
            }
        }
    }
    return 0;
}

// Loads the pitch envelope table, if the file has one.
s32 HuSndSeEnvTblLoad(u8 *base, UnkAudioTblHeader *hdr) {
    s32 i;
    u8 *src;

    if (hdr->envNum == 0) {
        D_800A97BC_main->envTbl = NULL;
        return 0;
    }
    if ((D_800A97BC_main->envTbl = HuSndAlloc(hdr->envTblSize)) == NULL) {
        return 1;
    }
    src = base + hdr->envTblOfs;
    HuSndRomRead((s32)D_800A97BC_main->envTbl, (s32)src, hdr->envTblSize, 0);
    for (i = 0; i < hdr->envNum; i++) {
        if (D_800A97BC_main->envTbl[i] != 0) {
            D_800A97BC_main->envTbl[i] += (s32)D_800A97BC_main->envTbl;
        }
    }
    return 0;
}

typedef struct UnkSfxLink3FB4 {
    /* 0x00 */ s32 value;
    /* 0x04 */ s32 startNo;
} UnkSfxLink3FB4;

typedef struct SfxCmdChannel {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 state;
    /* 0x08 */ char unk08[8];
    /* 0x10 */ s32 startNo;
    /* 0x14 */ char unk14[4];
    /* 0x18 */ s16 pitch;
    /* 0x1A */ s8 vol;
    /* 0x1B */ s8 pan;
    /* 0x1C */ s8 fxmix;
    /* 0x1D */ char unk1D[1];
    /* 0x1E */ s8 partNo;
    /* 0x1F */ s8 linkNum;
    /* 0x20 */ UnkSfxLink3FB4 links[16];
    /* 0xA0 */ char unkA0[0x12];
    /* 0xB2 */ u8 distVol;
    /* 0xB3 */ u8 distPan;
    /* 0xB4 */ f32 distPitch;
    /* 0xB8 */ char unkB8[0x44];
} SfxCmdChannel; // size: 0xFC

typedef struct UnkSfxCmd3FB4 {
    /* 0x00 */ s8 type;
    /* 0x01 */ s8 slot;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ union {
        s32 i;
        f32 f;
        struct {
            s16 hi;
            s16 lo;
        } s;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } arg;
} UnkSfxCmd3FB4; // size: 0x8

struct SfxStopChannel;
void HuSndSeChanStop(struct SfxStopChannel *ch);

#define SFX(i) ((SfxCmdChannel *)&D_800A97BC_main->channels[i])

// Runs the sound effect commands queued since the last frame.
void HuSndSeCmdExec(void) {
    UnkSfxCmd3FB4 *msg;
    SfxCmdChannel *e;
    SfxCmdChannel *e2;
    s32 i;
    s32 n;

    for (n = 0; n < D_800A97BC_main->cmdNum; n++) {
        msg = (UnkSfxCmd3FB4 *)&D_800A97BC_main->cmds[n];
        e = SFX(msg->slot);
        switch (msg->type) {
            case 0:
                e->flags = (e->flags & ~1) | 2;
                e->state = 3;
                break;
            case 1:
                e->flags |= 1;
                e->partNo = msg->arg.b.b3 & 0xF;
                e->linkNum = msg->arg.i >> 4;
                break;
            case 2:
                e->vol = msg->arg.b.b3;
                if (e->flags & 3) {
                    e->flags |= 0x10;
                } else {
                    e->flags |= 0x4000;
                    if (e->linkNum != 0) {
                        for (i = 0; i < e->linkNum; i++) {
                            e2 = SFX(e->links[i].value);
                            if (e2->startNo == e->links[i].startNo) {
                                e2->vol = msg->arg.b.b3;
                                e2->flags |= 0x4000;
                            }
                        }
                    }
                }
                break;
            case 4:
                for (i = 0; i < D_800A97BC_main->channelNum; i++) {
                    e2 = SFX(i);
                    e2->vol = msg->arg.b.b3;
                    if (e2->flags & 3) {
                        e2->flags |= 0x10;
                    } else {
                        e2->flags |= 0x4000;
                    }
                }
                break;
            case 3:
                for (i = 0; i < D_800A97BC_main->channelNum; i++) {
                    e2 = SFX(i);
                    if (e2->state == 4) {
                        e2->flags |= 0x4000;
                    }
                }
                D_800A97BC_main->masterVol = msg->arg.b.b3;
                D_800A97BC_main->fadeVol = 0x7F;
                D_800A97BC_main->fadeTimer = 0;
                break;
            case 5:
                e->pitch = msg->arg.s.lo;
                if (e->flags & 3) {
                    e->flags |= 0x40;
                } else {
                    e->flags |= 0x20000;
                    if (e->linkNum != 0) {
                        for (i = 0; i < e->linkNum; i++) {
                            e2 = SFX(e->links[i].value);
                            if (e2->startNo == e->links[i].startNo) {
                                e2->pitch = msg->arg.s.lo;
                                e2->flags |= 0x20000;
                            }
                        }
                    }
                }
                break;
            case 6:
                for (i = 0; i < D_800A97BC_main->channelNum; i++) {
                    e2 = SFX(i);
                    e2->pitch = msg->arg.s.lo;
                    if (e2->flags & 3) {
                        e2->flags |= 0x40;
                    } else {
                        e2->flags |= 0x20000;
                    }
                }
                break;
            case 7:
                e->pan = msg->arg.b.b3;
                if (e->flags & 3) {
                    e->flags |= 0x20;
                } else {
                    e->flags |= 0x8000;
                    if (e->linkNum != 0) {
                        for (i = 0; i < e->linkNum; i++) {
                            e2 = SFX(e->links[i].value);
                            if (e2->startNo == e->links[i].startNo) {
                                e2->pan = msg->arg.b.b3;
                                e2->flags |= 0x8000;
                            }
                        }
                    }
                }
                break;
            case 8:
                for (i = 0; i < D_800A97BC_main->channelNum; i++) {
                    e2 = SFX(i);
                    e2->pan = msg->arg.b.b3;
                    if (e2->flags & 3) {
                        e2->flags |= 0x20;
                    } else {
                        e2->flags |= 0x8000;
                    }
                }
                break;
            case 9:
                e->fxmix = msg->arg.b.b3;
                if (e->flags & 3) {
                    e->flags |= 0x80;
                } else {
                    e->flags |= 0x10000;
                    if (e->linkNum != 0) {
                        for (i = 0; i < e->linkNum; i++) {
                            e2 = SFX(e->links[i].value);
                            if (e2->startNo == e->links[i].startNo) {
                                e2->fxmix = msg->arg.b.b3;
                                e2->flags |= 0x10000;
                            }
                        }
                    }
                }
                break;
            case 10:
                for (i = 0; i < D_800A97BC_main->channelNum; i++) {
                    e2 = SFX(i);
                    e2->fxmix = msg->arg.b.b3;
                    if (e2->flags & 3) {
                        e2->flags |= 0x80;
                    } else {
                        e2->flags |= 0x10000;
                    }
                }
                break;
            case 11:
                HuSndSeChanStop((struct SfxStopChannel *)e);
                if (e->linkNum != 0) {
                    for (i = 0; i < e->linkNum; i++) {
                        e2 = SFX(e->links[i].value);
                        if (e2->startNo == e->links[i].startNo) {
                            HuSndSeChanStop((struct SfxStopChannel *)e2);
                        }
                    }
                }
                break;
            case 12:
                for (i = 0; i < D_800A97BC_main->channelNum; i++) {
                    HuSndSeChanStop((struct SfxStopChannel *)SFX(i));
                }
                break;
            case 13:
                D_800A97BC_main->fadeTimer = (msg->arg.i > 0) ? msg->arg.i : 1;
                D_800A97BC_main->fadeStep = 0x7F000000 / D_800A97BC_main->fadeTimer;
                D_800A97BC_main->fadeVol = 0x7F;
                break;
            case 14:
                for (i = 0; i < D_800A97BC_main->channelNum; i++) {
                    e2 = SFX(i);
                    if (e2->state >= 2) {
                        e2->state = 2;
                    }
                    if (e2->flags & 8) {
                        HuSndSeChanStop((struct SfxStopChannel *)e2);
                    }
                }
                D_800A97BC_main->pauseVol = 0x7E;
                break;
            case 15:
                D_800A97BC_main->pauseVol = 0x7F;
                for (i = 0; i < D_800A97BC_main->channelNum; i++) {
                    e2 = SFX(i);
                    if (e2->state == 2) {
                        e2->state = 4;
                        e2->flags |= 0x4000;
                    }
                }
                if (msg->arg.i != 0 && D_800A97BC_main->fadeTimer <= 0) {
                    D_800A97BC_main->fadeTimer = -msg->arg.i;
                    D_800A97BC_main->fadeStep = 0x7F000000 / msg->arg.i;
                    D_800A97BC_main->fadeVol = 0;
                }
                break;
            case 16:
                if (e->flags & 3) {
                    e->flags |= 0x100;
                } else {
                    e->flags |= 0x4000;
                }
                e->distVol = msg->arg.b.b3;
                break;
            case 17:
                if (e->flags & 3) {
                    e->flags |= 0x200;
                } else {
                    e->flags |= 0x8000;
                }
                e->distPan = msg->arg.b.b3;
                break;
            case 18:
                if (e->flags & 3) {
                    e->flags |= 0x400;
                } else {
                    e->flags |= 0x20000;
                }
                e->distPitch = msg->arg.f;
                break;
        }
    }
    D_800A97BC_main->cmdNum = 0;
}

#undef SFX


typedef struct SfxStopChannel {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 state;
    /* 0x08 */ s32 playState;
    /* 0x0C */ s16 voiceId;
} SfxStopChannel;

void n_alSndpSetSound(s16 id);
void n_alSndpStop(void);

// Stops a channel and its hardware voice.
void HuSndSeChanStop(SfxStopChannel *ch) {
    ch->flags = 0;
    ch->state = 0;
    if (ch->voiceId >= 0) {
        n_alSndpSetSound(ch->voiceId);
        n_alSndpStop();
        ch->state = 1;
        ch->flags |= 0x800;
    }
}

// Frees a stopped channel's hardware voice once it has gone silent.
void HuSndSeVoiceRelease(SfxStopChannel *ch) {
    if (ch->voiceId >= 0) {
        n_alSndpSetSound(ch->voiceId);
        ch->playState = n_alSndpGetState();
        if (ch->playState == 0 && (ch->flags & 0x800)) {
            alSndpDeallocate(ch->voiceId);
            ch->voiceId = -1;
            ch->flags &= ~0x800;
        }
    }
}

// Counts the channel if it is busy.
void HuSndSeChanCount(SfxStopChannel *ch) {
    switch (ch->state) {
        case 2:
        case 3:
        case 4:
            D_800A97BC_main->busyNum++;
            break;
        case 1:
            if (ch->voiceId < 0) {
                ch->state = 0;
            }
            break;
    }
}

typedef struct SfxStartChannel {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 state;
    /* 0x08 */ s32 playState;
    /* 0x0C */ s16 voiceId;
    /* 0x0E */ s16 soundNo;
    /* 0x10 */ s32 startNo;
    /* 0x14 */ char unk14[4];
    /* 0x18 */ s16 pitch;
    /* 0x1A */ s8 vol;
    /* 0x1B */ s8 pan;
    /* 0x1C */ s8 fxMix;
    /* 0x1D */ char priority[1];
    /* 0x1E */ s8 partNo;
    /* 0x1F */ s8 linkNum;
    /* 0x20 */ UnkAudioLink links[4];
    /* 0x40 */ s32 pc;
    /* 0x44 */ char unk44[6];
    /* 0x4A */ s16 wait;
    /* 0x4C */ char unk4C[4];
    /* 0x50 */ s8 scriptVol;
    /* 0x51 */ char unk51[1];
    /* 0x52 */ s8 scriptPan;
    /* 0x53 */ char unk53[1];
    /* 0x54 */ s8 scriptFxMix;
    /* 0x55 */ char unk55[9];
    /* 0x5E */ s8 loopCount;
    /* 0x5F */ char unk5F[2];
    /* 0x61 */ s8 loopDepth;
    /* 0x62 */ char unk62[10];
    /* 0x6C */ s8 stackDepth;
    /* 0x6D */ char unk6D[8];
    /* 0x75 */ u8 lfoType;
    /* 0x76 */ char unk76[2];
    /* 0x78 */ s16 lfoDepth;
    /* 0x7A */ char unk7A[10];
    /* 0x84 */ s8 keepFlags;
    /* 0x85 */ s8 slideF;
    /* 0x86 */ char unk86[6];
    /* 0x8C */ s32 envData;
    /* 0x90 */ char unk90[4];
    /* 0x94 */ f32 envScale;
    /* 0x98 */ char unk98[0x14];
    /* 0xAC */ f32 unkAC;
    /* 0xB0 */ char unkB0[2];
    /* 0xB2 */ s8 distVol;
    /* 0xB3 */ s8 distPan;
    /* 0xB4 */ f32 distPitch;
    /* 0xB8 */ s32 randFlags;
    /* 0xBC */ char unkBC[0x10];
    /* 0xCC */ s32 modMask;
    /* 0xD0 */ char unkD0[0x24];
    /* 0xF4 */ s32 releaseTime;
    /* 0xF8 */ char unkF8[4];
} SfxStartChannel; // size: 0xFC

typedef struct UnkSeqHdr {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ u8 flags;
    /* 0x03 */ char unk03[9];
    /* 0x0C */ UnkAudioLink parts[1];
} UnkSeqHdr;

// Starts a requested sound once the channels linked to it have finished.
void HuSndSeStartUpdate(SfxStartChannel *v) {
    UnkSeqHdr *hdr;
    UnkAudioLink *links;
    SfxStartChannel *e;
    s32 i;
    s32 n;
    s32 flags;

    if (!(v->flags & 1)) {
        return;
    }
    hdr = (UnkSeqHdr *)D_800A97BC_main->soundTbl[v->soundNo];
    if (D_800A97BC_main->pauseVol < 0x7F && !(hdr->flags & 1)) {
        return;
    }
    v->state = 3;
    if (v->playState == 1) {
        v->releaseTime = 184000000 / HuSndConfigGet()->unks1C24[0];
        n_alSndpStop();
        v->flags |= 0x800;
        return;
    }
    if (v->playState == 2) {
        return;
    }
    if (v->voiceId >= 0) {
        alSndpDeallocate(v->voiceId);
        v->voiceId = -1;
    }
    if (v->partNo > 0) {
        if (((SfxStartChannel *)D_800A97BC_main->channels)[v->links[0].value].startNo != v->links[0].startNo) {
            v->state = 0;
            v->flags = 0;
        }
        return;
    }
    n = v->linkNum;
    links = v->links;
    if (n != 0) {
        for (i = 0; i < n; i++) {
            e = &((SfxStartChannel *)D_800A97BC_main->channels)[links[i].value];
            if (e->startNo == links[i].startNo && e->voiceId >= 0) {
                return;
            }
        }
    }
    i = 0;
    flags = 0;
    if (hdr->flags & 1) {
        flags |= 4;
    }
    if (hdr->flags & 2) {
        flags |= 8;
    }
    do {
        v->pc = hdr->parts[v->partNo].value;
        v->wait = 0;
        v->scriptVol = 0x7F;
        v->scriptPan = 0x40;
        v->scriptFxMix = 0;
        v->lfoType = 0;
        v->lfoDepth = 0;
        v->envData = 0;
        v->envScale = 1.0f;
        v->keepFlags = 0;
        v->slideF = 0;
        v->loopDepth = 0;
        v->loopCount = 0;
        v->stackDepth = 0;
        v->randFlags = 0;
        v->modMask = 0;
        if (!(v->flags & 0x10)) {
            v->vol = D_800A97BC_main->defVol;
        }
        if (!(v->flags & 0x20)) {
            v->pan = D_800A97BC_main->defPan;
        }
        if (!(v->flags & 0x40)) {
            v->pitch = D_800A97BC_main->defPitch;
        }
        if (!(v->flags & 0x80)) {
            v->fxMix = D_800A97BC_main->defFxMix;
        }
        if (!(v->flags & 0x100)) {
            v->distVol = 0x7F;
        }
        if (!(v->flags & 0x200)) {
            v->distPan = 0x40;
        }
        if (!(v->flags & 0x400)) {
            v->distPitch = 1.0f;
        }
        v->unkAC = -1.0f;
        v->flags = flags;
        v->state = 4;
        for (; i < n; i++) {
            v = &((SfxStartChannel *)D_800A97BC_main->channels)[links[i].value];
            if (v->startNo == links[i].startNo) {
                break;
            }
        }
        i++;
    } while (i <= n);
}

typedef struct UnkSfxMod4D4C {
    /* 0x00 */ u16 value;
    /* 0x02 */ s16 mode;
} UnkSfxMod4D4C;

typedef struct SfxScriptChannel {
    /* 0x00 */ u32 flags;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ s32 playState;
    /* 0x0C */ char unk0C[8];
    /* 0x14 */ f32 basePitch;
    /* 0x18 */ char unk18[0x28];
    /* 0x40 */ u8 *pc;
    /* 0x44 */ char unk44[4];
    /* 0x48 */ s16 sampleNo;
    /* 0x4A */ s16 wait;
    /* 0x4C */ u16 scriptPitch;
    /* 0x4E */ char unk4E[2];
    /* 0x50 */ s8 scriptVol;
    /* 0x51 */ char unk51[1];
    /* 0x52 */ s8 scriptPan;
    /* 0x53 */ char unk53[1];
    /* 0x54 */ s8 scriptFxMix;
    /* 0x55 */ char unk55[3];
    /* 0x58 */ u16 loopPc[3];
    /* 0x5E */ u8 loopCnt[3];
    /* 0x61 */ s8 loopIdx;
    /* 0x62 */ char unk62[2];
    /* 0x64 */ u8 *stack[2];
    /* 0x6C */ s8 sp;
    /* 0x6D */ char unk6D[8];
    /* 0x75 */ u8 lfoType;
    /* 0x76 */ u8 lfoRate;
    /* 0x77 */ u8 lfoUnk77;
    /* 0x78 */ u16 lfoDepth;
    /* 0x7A */ char unk7A[4];
    /* 0x7E */ u16 lfoDelay;
    /* 0x80 */ char unk80[2];
    /* 0x82 */ u8 lfoActive;
    /* 0x83 */ char unk83[1];
    /* 0x84 */ s8 keepFlags;
    /* 0x85 */ u8 slideF;
    /* 0x86 */ u16 slideAmount;
    /* 0x88 */ u16 slideTimer;
    /* 0x8A */ u16 slideLength;
    /* 0x8C */ s32 envData;
    /* 0x90 */ char unk90[4];
    /* 0x94 */ f32 envScale;
    /* 0x98 */ u16 envDelay;
    /* 0x9A */ s16 envWait;
    /* 0x9C */ char unk9C[0x1C];
    /* 0xB8 */ u32 randFlags;
    /* 0xBC */ u8 volRandMax;
    /* 0xBD */ u8 volRandMin;
    /* 0xBE */ u8 volRandTime;
    /* 0xBF */ char unkBF[1];
    /* 0xC0 */ u8 panRandMax;
    /* 0xC1 */ u8 panRandMin;
    /* 0xC2 */ u8 panRandTime;
    /* 0xC3 */ char unkC3[1];
    /* 0xC4 */ u16 pitchRandMax;
    /* 0xC6 */ u16 pitchRandMin;
    /* 0xC8 */ u8 pitchRandTime;
    /* 0xC9 */ char unkC9[3];
    /* 0xCC */ u32 modMask;
    /* 0xD0 */ UnkSfxMod4D4C mods[3];
    /* 0xDC */ char unkDC[0x10];
    /* 0xEC */ s32 attackTime;
    /* 0xF0 */ s32 decayTime;
    /* 0xF4 */ s32 releaseTime;
    /* 0xF8 */ u8 attackVol;
    /* 0xF9 */ u8 decayVol;
} SfxScriptChannel;

struct UnkVarLenReader;
s32 HuSndSeScriptReadVar(struct UnkVarLenReader *reader);

// Runs a sound effect's script: notes, waits, loops, calls, volume, pan and pitch changes.
void HuSndSeScriptExec(SfxScriptChannel *e) {
    u8 *p;
    u8 *op;
    u8 *cnt;
    s8 i;
    u16 bit;

    if (e->flags & 0x1000) {
        return;
    }
    if (e->wait != 0) {
        e->wait--;
        return;
    }
    p = e->pc;
    if (p == NULL) {
        e->flags |= 0x40000;
        return;
    }
    while (e->wait == 0) {
        op = p++;
        if (!(*op & 0x80)) {
            e->wait = HuSndSeScriptReadVar((struct UnkVarLenReader *)&p);
        }
        switch (*op & 0x7F) {
            case 2:
                cnt = &e->loopCnt[e->loopIdx];
                if (*cnt != 0) {
                    if (((u32)p & 0xFFFF) != e->loopPc[e->loopIdx]) {
                        if (e->loopIdx == 2) {
                            p += 3;
                            break;
                        }
                        e->loopIdx++;
                        cnt = &e->loopCnt[e->loopIdx];
                        *cnt = 0;
                    } else if (*cnt == 1) {
                        (*cnt)--;
                        if (e->loopIdx != 0) {
                            e->loopIdx--;
                        }
                        p += 3;
                        break;
                    } else {
                        (*cnt)--;
                    }
                    if (*cnt != 0) {
                        goto jump;
                    }
                }
                if (*p == 0) {
                    p += 3;
                    break;
                }
                *cnt = *p;
                e->loopPc[e->loopIdx] = (u16)(u32)p;
            jump:
                p++;
                p = op + (s16)((p[0] << 8) | p[1]);
                break;
            case 3:
                p = op + ((p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3]);
                break;
            case 4: {
                s32 off = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];

                p += 4;
                if (e->sp < 2) {
                    e->stack[e->sp++] = p;
                    p = op + off;
                }
                break;
            }
            case 0x10:
                if (e->sampleNo < 0 && ((e->flags & 0x1000) || e->playState != 0)) {
                    p = op;
                    e->wait = 1;
                    break;
                }
                e->scriptPitch = (p[0] << 8) | p[1];
                p += 2;
                e->flags |= 0x1000;
                if (e->keepFlags & 8) {
                    e->keepFlags &= ~8;
                } else {
                    e->slideF = 0;
                }
                if (e->modMask != 0) {
                    for (i = 0; i < 3; i++) {
                        bit = 1 << i;
                        if (bit & e->modMask) {
                            if (e->mods[i].mode & 8) {
                                e->mods[i].mode &= ~8;
                            } else {
                                e->modMask &= ~bit;
                            }
                        }
                    }
                }
                break;
            case 0x11:
                e->flags |= 0x2000;
                break;
            case 0x12:
                e->sampleNo = (p[0] << 8) | p[1];
                p += 2;
                e->flags = (e->flags & 0xFA0FFFFF) | 0x2000000;
                break;
            case 0x13:
                e->sampleNo = ((p[0] << 8) | p[1]) | 0x8000;
                p += 2;
                e->flags = (e->flags & 0xFA0FFFFF) | 0x2000000;
                break;
            case 0x14:
                e->scriptVol = *p++ & 0x7F;
                e->flags |= 0x4000;
                break;
            case 0x15:
                i = *p++;
                e->scriptVol += i;
                if (e->scriptVol < 0) {
                    if (i < 0) {
                        e->scriptVol = 0;
                    } else {
                        e->scriptVol = 0x7F;
                    }
                }
                e->flags |= 0x4000;
                break;
            case 0x16:
                e->scriptPan = *p++ & 0x7F;
                e->flags |= 0x8000;
                break;
            case 0x17:
                i = *p++;
                e->scriptPan += i;
                if (e->scriptPan < 0) {
                    if (i < 0) {
                        e->scriptPan = 0;
                    } else {
                        e->scriptPan = 0x7F;
                    }
                }
                e->flags |= 0x8000;
                break;
            case 0x19:
                e->scriptPitch = (p[0] << 8) | p[1];
                p += 2;
                e->flags |= 0x20000;
                break;
            case 0x1A:
                e->scriptPitch += (p[0] << 8) | p[1];
                p += 2;
                e->flags |= 0x20000;
                break;
            case 0x1B:
                e->scriptFxMix = *p++ & 0x7F;
                e->flags |= 0x10000;
                break;
            case 0x20:
                e->lfoType = p[0];
                e->lfoRate = p[1];
                e->lfoDelay = (p[2] << 8) | p[3];
                e->lfoDepth = 0;
                e->lfoUnk77 = 0;
                e->lfoActive = 0;
                p += 4;
                break;
            case 0x21:
                e->lfoDepth = (p[0] << 8) | p[1];
                p += 2;
                break;
            case 0x22:
                e->slideF = p[0];
                e->slideAmount = (p[1] << 8) | p[2];
                e->slideLength = (p[3] << 8) | p[4];
                e->slideTimer = 0;
                e->keepFlags |= 8;
                p += 5;
                break;
            case 0x23:
                if (D_800A97BC_main->envTbl != NULL) {
                    e->envData = D_800A97BC_main->envTbl[p[0]];
                    e->envDelay = (p[1] << 8) | p[2];
                    e->envWait = -1;
                }
                p += 3;
                break;
            case 0x24:
                e->envScale = ((p[0] << 8) | p[1]) / 100.0f;
                p += 2;
                break;
            case 0x25:
                e->envData = 0;
                break;
            case 0x30:
                e->attackVol = *p++ & 0x7F;
                if (e->flags & 0x2000000) {
                    e->flags |= 0x100000;
                }
                break;
            case 0x31:
                e->decayVol = *p++ & 0x7F;
                if (e->flags & 0x2000000) {
                    e->flags |= 0x200000;
                }
                break;
            case 0x32:
                e->attackTime = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
                p += 4;
                if (e->flags & 0x2000000) {
                    e->flags |= 0x400000;
                }
                break;
            case 0x33:
                e->decayTime = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
                p += 4;
                if (e->flags & 0x2000000) {
                    e->flags |= 0x800000;
                }
                break;
            case 0x34:
                if (e->sampleNo < 0) {
                    e->releaseTime = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
                    if (e->flags & 0x2000000) {
                        e->flags |= 0x1000000;
                    }
                }
                p += 4;
                break;
            case 0x35:
                bit = (p[0] << 8) | p[1];
                p += 2;
                e->basePitch = (f32)bit / (f32)HuSndConfigGet()->unks1C24[0];
                if (e->flags & 0x2000000) {
                    e->flags |= 0x4000000;
                }
                break;
            case 0x40:
                e->volRandMin = p[0];
                e->volRandMax = p[1];
                e->volRandTime = p[2];
                e->randFlags |= 1;
                p += 3;
                break;
            case 0x41:
                e->randFlags &= ~1;
                break;
            case 0x42:
                e->panRandMin = p[0];
                e->panRandMax = p[1];
                e->panRandTime = p[2];
                e->randFlags |= 2;
                p += 3;
                break;
            case 0x43:
                e->randFlags &= ~2;
                break;
            case 0x44:
                e->pitchRandMin = (p[0] << 8) | p[1];
                e->pitchRandMax = (p[2] << 8) | p[3];
                e->pitchRandTime = p[4];
                e->randFlags |= 4;
                p += 5;
                break;
            case 0x45:
                e->randFlags &= ~4;
                break;
            case 0x50:
                i = *p++;
                e->mods[i].value = 0;
                break;
            case 0x51:
                i = p[0];
                e->mods[i].value = (p[1] << 8) | p[2];
                p += 3;
                break;
            case 0x52:
                i = p[0];
                e->mods[i].value += (p[1] << 8) | p[2];
                p += 3;
                break;
            case 0x58:
                i = *p++;
                e->mods[i].mode = 9;
                e->modMask |= 1 << i;
                break;
            case 0x59:
                i = *p++;
                e->mods[i].mode = 10;
                e->modMask |= 1 << i;
                break;
            case 0x5A:
                i = *p++;
                e->mods[i].mode = 11;
                e->modMask |= 1 << i;
                break;
            case 1:
                break;
            case 0:
                if (e->sp != 0) {
                    p = e->stack[--e->sp];
                    e->wait = 0;
                    break;
                }
                if (e->sampleNo < 0 && ((e->flags & 0x1000) || e->playState != 0)) {
                    p = op;
                    e->wait = 1;
                    break;
                }
            default:
                e->flags |= 0x40000;
                e->wait = 1;
                break;
        }
    }
    e->pc = p;
    e->wait--;
}


typedef struct UnkVarLenReader {
    /* 0x00 */ u8 *cur;
} UnkVarLenReader;

// Reads a variable length number from a sound script.
s32 HuSndSeScriptReadVar(UnkVarLenReader *reader) {
    s32 value = 0;
    s32 c;

    for (c = *reader->cur++; c & 0x80; c = *reader->cur++) {
        value = ((c & 0x7F) | value) << 7;
    }
    return value + c;
}

typedef struct SfxLfo {
    /* 0x00 */ s32 flags;
    /* 0x04 */ char unk04[0x6C];
    /* 0x70 */ f32 randValue;
    /* 0x74 */ s8 phase;
    /* 0x75 */ u8 type;
    /* 0x76 */ u8 rate;
    /* 0x77 */ char unk77[3];
    /* 0x7A */ s16 time;
    /* 0x7C */ s16 period;
    /* 0x7E */ s16 delay;
    /* 0x80 */ s16 delayInit;
    /* 0x82 */ s8 active;
} SfxLfo;


// Returns the next value of a channel's low frequency oscillator.
f32 HuSndSeLfoUpdate(SfxLfo *lfo) {
    f32 v;
    f32 half;

    if (lfo->type == 0) {
        return 0.0f;
    }
    if (lfo->flags & 0x1000) {
        switch (lfo->type) {
            case 4:
                lfo->phase = 1;
                lfo->period = 0x105 - lfo->rate;
                break;
            case 2:
                lfo->phase = 0;
            case 1:
            case 3:
                lfo->period = 0x105 - lfo->rate;
                break;
            case 5:
                lfo->period = (0x105 - lfo->rate) / 2;
                lfo->randValue = 0.0f;
                break;
        }
        lfo->time = 0;
        lfo->delayInit = lfo->delay;
        lfo->active = 1;
    }
    if (lfo->active == 0) {
        return 0.0f;
    }
    if (lfo->delay != 0) {
        lfo->delay--;
        return 0.0f;
    }
    switch (lfo->type) {
        case 1:
            if (lfo->time >= lfo->period) {
                lfo->time = 0;
            }
            v = (f32)lfo->time / (f32)lfo->period;
            v = sinf(v * 6.2831855f);
            break;
        case 2:
            if (lfo->time >= lfo->period / 4) {
                lfo->phase++;
                if (lfo->phase >= 4) {
                    lfo->phase = 0;
                }
                lfo->time = 0;
            }
            v = (f32)lfo->time / (f32)(lfo->period / 4);
            switch (lfo->phase) {
                case 1:
                    v = 1.0f - v;
                    break;
                case 3:
                    v = 1.0f - v;
                case 2:
                    v = -v;
                    break;
            }
            break;
        case 3:
            if (lfo->time > lfo->period) {
                lfo->time = 0;
            }
            half = (f32)lfo->period / 2.0f;
            v = ((f32)lfo->time - half) / half;
            break;
        case 4:
            if (lfo->time >= lfo->period) {
                lfo->time = 0;
                lfo->phase *= -1;
            }
            v = lfo->phase;
            break;
        case 5:
            if (lfo->time >= lfo->period) {
                lfo->time = 0;
                lfo->randValue = (100 - guRandom() % 201) / 100.0f;
            }
            v = lfo->randValue;
            break;
    }
    lfo->time += 2;
    return v;
}

typedef struct UnkSndModEntry {
    /* 0x00 */ s16 value;
    /* 0x02 */ s16 type;
} UnkSndModEntry;

typedef struct SfxEnvelope {
    /* 0x00 */ s32 attackTime;
    /* 0x04 */ s32 decayTime;
    /* 0x08 */ s32 releaseTime;
    /* 0x0C */ u8 attackVol;
    /* 0x0D */ u8 decayVol;
    /* 0x0E */ char unkE[2];
} SfxEnvelope; // size: 0x10

typedef struct SfxMixChannel {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 state;
    /* 0x08 */ s32 playState;
    /* 0x0C */ s16 voiceId;
    /* 0x0E */ char unk0E[6];
    /* 0x14 */ f32 basePitch;
    /* 0x18 */ s16 pitch;
    /* 0x1A */ s8 vol;
    /* 0x1B */ s8 pan;
    /* 0x1C */ s8 fxMix;
    /* 0x1D */ char unk1D[0x2B];
    /* 0x48 */ s16 sampleNo;
    /* 0x4A */ char unk4A[2];
    /* 0x4C */ s16 scriptPitch;
    /* 0x4E */ s16 modPitch;
    /* 0x50 */ s8 scriptVol;
    /* 0x51 */ s8 modVol;
    /* 0x52 */ s8 scriptPan;
    /* 0x53 */ s8 modPan;
    /* 0x54 */ s8 scriptFxMix;
    /* 0x55 */ char unk55[0x23];
    /* 0x78 */ s16 lfoDepth;
    /* 0x7A */ char unk7A[0xB];
    /* 0x85 */ s8 slideF;
    /* 0x86 */ s16 slideAmount;
    /* 0x88 */ s16 slideTimer;
    /* 0x8A */ s16 slideLength;
    /* 0x8C */ u8 *envData;
    /* 0x90 */ u8 *envPtr;
    /* 0x94 */ f32 envScale;
    /* 0x98 */ s16 envDelay;
    /* 0x9A */ s16 envWait;
    /* 0x9C */ s16 envStep;
    /* 0x9E */ s16 envHold;
    /* 0xA0 */ s8 envCount;
    /* 0xA1 */ char unkA1[0x11];
    /* 0xB2 */ s8 distVol;
    /* 0xB3 */ s8 distPan;
    /* 0xB4 */ f32 distPitch;
    /* 0xB8 */ s32 randFlags;
    /* 0xBC */ s8 volRandMax;
    /* 0xBD */ s8 volRandMin;
    /* 0xBE */ u8 volRandTime;
    /* 0xBF */ u8 volRandTimer;
    /* 0xC0 */ s8 panRandMax;
    /* 0xC1 */ s8 panRandMin;
    /* 0xC2 */ u8 panRandTime;
    /* 0xC3 */ u8 panRandTimer;
    /* 0xC4 */ s16 pitchRandMax;
    /* 0xC6 */ s16 pitchRandMin;
    /* 0xC8 */ u8 pitchRandTime;
    /* 0xC9 */ u8 pitchRandTimer;
    /* 0xCA */ s16 pitchRandValue;
    /* 0xCC */ s32 modMask;
    /* 0xD0 */ UnkSndModEntry mods[3];
    /* 0xDC */ SfxEnvelope *sound;
    /* 0xE0 */ s32 sampleRate;
    /* 0xE4 */ char unkE4[5];
    /* 0xE9 */ u8 sampleVol;
    /* 0xEA */ char unkEA[2];
    /* 0xEC */ SfxEnvelope envelope;
} SfxMixChannel;

// Adds up the pitch changes: LFO, slide, envelope, random and modifiers. scale is the current LFO
// value, which is multiplied by the depth.
void HuSndSePitchUpdate(SfxMixChannel *v, f32 scale) {
    f32 pitch = 0.0f;
    s32 i;
    s32 n;

    if (v->flags & 0x1000) {
        v->modPitch = 0;
    }
    if (v->lfoDepth != 0) {
        pitch = v->lfoDepth * scale + 1e-05f;
    }
    if (v->slideF == 1) {
        if (v->slideTimer >= v->slideLength) {
            v->slideF = 0;
            v->scriptPitch += v->slideAmount;
            pitch += 1e-05f;
        } else {
            pitch += (f32)v->slideTimer / (f32)v->slideLength * v->slideAmount;
        }
        v->slideTimer++;
    }
    if (v->envData != NULL) {
        if (v->flags & 0x1000) {
            v->envWait = v->envDelay;
            v->envPtr = v->envData;
            v->envCount = 0;
            v->envHold = 0;
            v->envStep = 0;
        }
        if (v->envWait >= 0) {
            if (v->envWait != 0) {
                v->envWait--;
            } else {
                if (v->envCount == 0) {
                    if ((v->envCount = *v->envPtr++) == 0) {
                        v->envPtr = v->envData;
                        v->envCount = *v->envPtr++;
                        v->envHold = 0;
                    }
                    if (v->envCount == -0x80) {
                        if (v->envStep == v->envHold) {
                            v->scriptPitch += v->envStep;
                        } else {
                            v->scriptPitch += v->envHold;
                        }
                        v->envWait = -1;
                        v->envCount = 0;
                    } else {
                        v->envStep = ((v->envPtr[0] << 8) | v->envPtr[1]) * v->envScale;
                        v->envPtr += 2;
                        if (v->envCount < 0) {
                            v->envHold += v->envStep;
                        }
                        if (v->envCount > 0) {
                            v->envHold = v->envStep;
                        }
                        if (v->envCount == 0) {
                            v->envData = NULL;
                        }
                    }
                }
                if (v->envCount > 0) {
                    v->envCount--;
                    pitch += v->envStep;
                }
                if (v->envCount < 0) {
                    v->envCount++;
                    pitch += v->envHold;
                }
                pitch += 1e-05f;
            }
        }
    }
    if (v->randFlags & 4) {
        v->pitchRandTimer--;
        if ((v->flags & 0x1000) || (v->pitchRandTimer == 0 && v->pitchRandTime != 0)) {
            v->pitchRandTimer = v->pitchRandTime;
            n = v->pitchRandMax - v->pitchRandMin + 1;
            v->pitchRandValue = guRandom() % n + v->pitchRandMin;
        }
        pitch += v->pitchRandValue + 1e-05f;
    }
    if (v->modMask != 0) {
        for (i = 0; i < 3; i++) {
            n = 1 << i;
            if ((n & v->modMask) && v->mods[i].type == 3) {
                pitch += v->mods[i].value + 1e-05f;
            }
        }
    }
    if (pitch != 0.0f) {
        v->modPitch = pitch;
        v->flags |= 0x20000;
    }
}


// Applies random pan and pan modifiers.
void HuSndSePanModUpdate(SfxMixChannel *v) {
    s32 sum = 0;
    s32 found = 0;
    s32 i;
    s32 n;

    if (v->flags & 0x1000) {
        v->modPan = 0;
    }
    if (v->randFlags & 2) {
        v->panRandTimer--;
        if ((v->flags & 0x1000) || (v->panRandTimer == 0 && v->panRandTime != 0)) {
            v->panRandTimer = v->panRandTime;
            n = v->panRandMax - v->panRandMin + 1;
            v->scriptPan = v->panRandMin + guRandom() % n;
            v->flags |= 0x8000;
        }
    }
    if (v->modMask != 0) {
        for (i = 0; i < 3; i++) {
            n = 1 << i;
            if ((n & v->modMask) && v->mods[i].type == 2) {
                sum += v->mods[i].value;
                found = 1;
            }
        }
    }
    if (found) {
        v->modPan = sum;
        v->flags |= 0x8000;
    }
}

// Applies random volume and volume modifiers.
void HuSndSeVolModUpdate(SfxMixChannel *v) {
    s32 sum = 0;
    s32 found = 0;
    s32 i;
    s32 n;

    if (v->flags & 0x1000) {
        v->modVol = 0;
    }
    if (v->randFlags & 1) {
        v->volRandTimer--;
        if ((v->flags & 0x1000) || (v->volRandTimer == 0 && v->volRandTime != 0)) {
            v->volRandTimer = v->volRandTime;
            n = v->volRandMax - v->volRandMin + 1;
            v->scriptVol = v->volRandMin + guRandom() % n;
            v->flags |= 0x4000;
        }
    }
    if (v->modMask != 0) {
        for (i = 0; i < 3; i++) {
            n = 1 << i;
            if ((n & v->modMask) && v->mods[i].type == 1) {
                sum += v->mods[i].value;
                found = 1;
            }
        }
    }
    if (found) {
        v->modVol = sum;
        v->flags |= 0x4000;
    }
}

void n_alSndpSetPriority(s16 id, u8 priority);
void HuSndSeVoiceParamSet(SfxMixChannel *v, s32 force);

// Gets a hardware voice for a starting sound and updates it, or releases it when the script ends.
void HuSndSeVoiceUpdate(SfxMixChannel *v) {
    s32 start;
    s32 rate;
    s16 id;

    if (v->flags & 0x40000) {
        switch (v->playState) {
            case 1:
                v->envelope.releaseTime = 184000000 / HuSndConfigGet()->unks1C24[0];
                n_alSndpStop();
            case 2:
                v->state = 1;
                break;
            default:
                v->state = 0;
                break;
        }
        v->flags = 0x800;
        return;
    }
    start = 0;
    if (v->flags & 0x1000) {
        if (v->playState == 0) {
            start = 1;
            v->flags &= ~0x1000;
        } else if (v->sampleNo >= 0) {
            n_alSndpStop();
            v->flags |= 0x800;
        }
    }
    if (start) {
        if (v->flags & 0x2000000) {
            rate = v->sampleNo & 0x7FFF;
            bcopy(&((SfxSample *)D_800A97BC_main->samples)[rate], &v->sound, 0x10);
            if (v->flags & 0x1F00000) {
                if (!(v->flags & 0x100000)) {
                    v->envelope.attackVol = v->sound->attackVol;
                }
                if (!(v->flags & 0x200000)) {
                    v->envelope.decayVol = v->sound->decayVol;
                }
                if (!(v->flags & 0x400000)) {
                    v->envelope.attackTime = v->sound->attackTime;
                }
                if (!(v->flags & 0x800000)) {
                    v->envelope.decayTime = v->sound->decayTime;
                }
                if (!(v->flags & 0x1000000)) {
                    v->envelope.releaseTime = v->sound->releaseTime;
                }
            } else {
                bcopy(v->sound, &v->envelope, 0x10);
            }
            v->sound = &v->envelope;
            if (v->sampleNo >= 0) {
                v->envelope.releaseTime = 184000000 / HuSndConfigGet()->unks1C24[0];
            }
            if (!(v->flags & 0x4000000)) {
                rate = v->sampleRate;
                v->basePitch = (f32)rate / (f32)HuSndConfigGet()->unks1C24[0];
            }
            v->sampleRate = 0;
            v->flags &= 0xF80FFFFF;
        }
        v->voiceId = id = alSndpAllocate((ALSound *)&v->sound);
        if (id >= 0) {
            n_alSndpSetPriority(id, 20);
        }
    }
    HuSndSeVoiceParamSet(v, start);
}

void n_alSndpSetVol(s16);
void n_alSndpSetPan(u8);
void n_alSndpSetPitch(f32);
void n_alSndpSetFXMix(u8);
void n_alSndpPlay(void);

// Sends changed volume, pan, pitch and reverb amount to the hardware voice.
void HuSndSeVoiceParamSet(SfxMixChannel *v, s32 force) {
    s32 val;
    s32 tmp;
    s32 tmp2;
    s32 tmp3;

    if (v->voiceId >= 0) {
        n_alSndpSetSound(v->voiceId);
        if ((v->flags & 0x4000) || force) {
            val = v->modVol + v->scriptVol;
            if (val >= 0x80) {
                val = 0x7F;
            }
            if (val < 0) {
                val = 0;
            }
            val = val * D_800A97BC_main->fadeVol * v->vol * v->sampleVol / 2048383;
            val = val * D_800A97BC_main->masterVol * D_800A97BC_main->fileVol * v->distVol / 2048383;
            if (!(v->flags & 4)) {
                val = val * D_800A97BC_main->pauseVol / 127;
            }
            n_alSndpSetVol(HuSndVolConvert(val));
        }
        if ((v->flags & 0x8000) || force) {
            val = 0x40;
            if (!(D_800CB8AC_main & 1)) {
                val = v->modPan + v->scriptPan;
                tmp = v->distPan;
                tmp2 = v->pan - 0x40;
                tmp += tmp2;
                tmp3 = val - 0x40;
                val = tmp + tmp3;
                if (val < 0) {
                    val = 0;
                }
                if (val >= 0x80) {
                    val = 0x7F;
                }
            }
            n_alSndpSetPan(val);
        }
        if ((v->flags & 0x20000) || force) {
            val = v->pitch + v->modPitch;
            n_alSndpSetPitch(alCents2Ratio(val + v->scriptPitch) * v->basePitch * v->distPitch);
        }
        if ((v->flags & 0x10000) || force) {
            if (v->scriptFxMix != 0) {
                val = v->scriptFxMix;
            } else {
                val = v->fxMix;
            }
            n_alSndpSetFXMix(val);
        }
        if (force && v->playState == 0) {
            n_alSndpPlay();
        }
        if (v->flags & 0x2000) {
            n_alSndpStop();
            v->flags |= 0x800;
        }
        v->flags &= ~0x3E000;
    }
}

// Lowers the volume in steps while effects are being paused.
void HuSndSePauseRampStep(void) {
    switch (D_800A97BC_main->pauseVol) {
        case 0x7e:
            D_800A97BC_main->pauseVol = 0x40;
            break;
        case 0x40:
            D_800A97BC_main->pauseVol = 10;
            break;
        case 10:
            D_800A97BC_main->pauseVol = 0;
            break;
        case 0:
            D_800A97BC_main->pauseVol = -1;
            break;
    }
}

// Steps the fade of all sound effects. They are stopped when a fade out ends.
void HuSndSeFadeUpdate(void) {
    s32 i;
    SfxChannel *entry;

    if (D_800A97BC_main->fadeTimer > 0) {
        if (--D_800A97BC_main->fadeTimer != 0) {
            i = (D_800A97BC_main->fadeStep * D_800A97BC_main->fadeTimer) >> 24;
            if (i != D_800A97BC_main->fadeVol) {
                D_800A97BC_main->fadeVol = i;
                for (i = 0; i < D_800A97BC_main->channelNum; i++) {
                    entry = &D_800A97BC_main->channels[i];
                    if (entry->state == 4) {
                        entry->flags |= 0x4000;
                    }
                }
            }
        } else {
            for (i = 0; i < D_800A97BC_main->channelNum; i++) {
                HuSndSeChanStop((SfxStopChannel *)&D_800A97BC_main->channels[i]);
            }
            D_800A97BC_main->fadeVol = 0x7F;
        }
    }
    if (D_800A97BC_main->fadeTimer < 0) {
        if (++D_800A97BC_main->fadeTimer != 0) {
            i = 0x7F - ((-D_800A97BC_main->fadeTimer * D_800A97BC_main->fadeStep) >> 24);
        } else {
            i = 0x7F;
        }
        if (i != D_800A97BC_main->fadeVol) {
            D_800A97BC_main->fadeVol = i;
            for (i = 0; i < D_800A97BC_main->channelNum; i++) {
                entry = &D_800A97BC_main->channels[i];
                if (entry->state == 4) {
                    entry->flags |= 0x4000;
                }
            }
        }
    }
}

typedef struct {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ s32 sbfRom;
    /* 0x10 */ char unk10[0x44];
    /* 0x54 */ s32 channelNum;
    /* 0x58 */ s32 eventNum;
    /* 0x5C */ char unk5C[0x10];
    /* 0x6C */ UnkAudioTblHeader *tblHeader;
} UnkAudioInit;

typedef struct {
    /* 0x00 */ s32 maxSounds;
    /* 0x04 */ s32 maxEvents;
    /* 0x08 */ void *heap;
} UnkAudioSndpConfig;

void n_alSndpNew(void *sndp, UnkAudioSndpConfig *c);

// Loads the SBF0 tables and creates the channels and the hardware sound player.
s32 HuSndSeInit(void *config, void *heap, s32 soundNum, s8 fileVol) {
    UnkAudioInit *init = config;
    UnkAudioTblHeader *hdr = init->tblHeader;
    UnkAudioSndpConfig c;
    s32 size;

    if (soundNum == 0) {
        D_800A97BC_main = NULL;
        return 0;
    }
    if ((D_800A97BC_main = HuSndAlloc(0x458)) == NULL) {
        return 1;
    }
    bzero(D_800A97BC_main, 0x458);
    HuSndRomRead((s32)hdr, init->sbfRom + 0x40, 0x34, 0);
    if (HuSndSeSampleTblLoad(init->sbfRom, hdr) != 0) {
        return 2;
    }
    if (HuSndSeTblLoad((u8 *)init->sbfRom, hdr) != 0) {
        return 3;
    }
    if (HuSndSeEnvTblLoad((u8 *)init->sbfRom, hdr) != 0) {
        return 4;
    }
    size = init->channelNum * sizeof(SfxChannel);
    if ((D_800A97BC_main->channels = HuSndAlloc(size)) == NULL) {
        return 5;
    }
    bzero(D_800A97BC_main->channels, size);
    c.maxSounds = init->channelNum;
    c.maxEvents = init->eventNum;
    c.heap = heap;
    if ((D_800A97BC_main->sndp = HuSndAlloc(0x54)) == NULL) {
        return 6;
    }
    n_alSndpNew(D_800A97BC_main->sndp, &c);
    D_800A97BC_main->channelNum = init->channelNum;
    D_800A97BC_main->soundNum = soundNum;
    D_800A97BC_main->fileVol = fileVol;
    D_800A97BC_main->defPan = 0x40;
    D_800A97BC_main->masterVol = D_800A97BC_main->fadeVol = D_800A97BC_main->pauseVol = D_800A97BC_main->defVol = 0x7F;
    D_800A97BC_main->nearDist = 50.0f;
    D_800A97BC_main->farDist = 500.0f;
    D_800A97BC_main->unk44E = 10;
    D_800A97BC_main->unk450 = 1224.0f;
    D_800A97BC_main->unk454 = 1.0f;
    for (size = 0; size < D_800A97BC_main->channelNum; size++) {
        D_800A97BC_main->channels[size].voiceId = -1;
    }
    return 0;
}

// Queues a sound effect command.
void HuSndSeCmdPush(s32 voiceSlot, s32 cmdType, s32 cmdArg) {
    u32 mask;
    AudioCmd *cmd;

    mask = osSetIntMask(1);
    cmd = &D_800A97BC_main->cmds[D_800A97BC_main->cmdNum];
    cmd->cmdType = cmdType;
    cmd->voiceSlot = voiceSlot;
    cmd->cmdArg.i = cmdArg;
    if (++D_800A97BC_main->cmdNum >= 128) {
        HuSndError(0, 0x200);
        D_800A97BC_main->cmdNum = 0;
    }
    osSetIntMask(mask);
}

// Queues a sound effect command with a float argument.
void HuSndSeCmdPushF(s32 voiceSlot, s32 cmdType, f32 cmdArg) {
    u32 mask;
    AudioCmd *cmd;

    mask = osSetIntMask(1);
    cmd = &D_800A97BC_main->cmds[D_800A97BC_main->cmdNum];
    cmd->cmdType = cmdType;
    cmd->voiceSlot = voiceSlot;
    cmd->cmdArg.f = cmdArg;
    if (++D_800A97BC_main->cmdNum >= 128) {
        HuSndError(0, 0x200);
        D_800A97BC_main->cmdNum = 0;
    }
    osSetIntMask(mask);
}

// Per-frame sound effect update.
void HuSndSeUpdate(void) {
    s32 i;
    SfxChannel *entry;

    if (D_800A97BC_main == NULL || *(s32 *)&D_800A97BC_main->lockF != 0) {
        return;
    }
    D_800A97BC_main->updatingF = 1;
    D_800A97BC_main->busyNum = 0;
    HuSndSeCmdExec();
    HuSndSePauseRampStep();
    for (i = 0; i < D_800A97BC_main->channelNum; i++) {
        entry = &D_800A97BC_main->channels[i];
        HuSndSeVoiceRelease((SfxStopChannel *)entry);
        HuSndSeStartUpdate((SfxStartChannel *)entry);
        HuSndSeChanCount((SfxStopChannel *)entry);
        if (entry->state != 4) {
            if (entry->state == 2) {
                if (D_800A97BC_main->pauseVol >= 0) {
                    entry->flags |= 0x4000;
                    HuSndSeVoiceParamSet((SfxMixChannel *)entry, 0);
                }
            }
        } else {
            HuSndSeScriptExec((SfxScriptChannel *)entry);
            HuSndSePitchUpdate((SfxMixChannel *)entry, HuSndSeLfoUpdate((SfxLfo *)entry));
            HuSndSePanModUpdate((SfxMixChannel *)entry);
            HuSndSeVolModUpdate((SfxMixChannel *)entry);
            HuSndSeVoiceUpdate((SfxMixChannel *)entry);
            if (entry->state < 2) {
                D_800A97BC_main->busyNum--;
            }
        }
    }
    if (D_800A97BC_main->pauseVol == 0x7F) {
        HuSndSeFadeUpdate();
    }
    D_800A97BC_main->updatingF = 0;
}


// Stops every hardware voice and removes the sound player.
void HuSndSeVoicesStop(void) {
    SfxChannel *entry;
    s32 i;

    if (D_800A97BC_main != NULL) {
        for (i = 0; i < D_800A97BC_main->channelNum; i++) {
            entry = &D_800A97BC_main->channels[i];
            if (entry->voiceId >= 0) {
                n_alSndpSetSound(entry->voiceId);
                n_alSndpStop();
            }
        }
        n_alSndpDelete();
    }
}

// Returns the sound effect driver's work area.
SfxWork *HuSndSeWorkGet(void) {
    return D_800A97BC_main;
}

// Forgets the sound effect driver's work area.
void HuSndSeWorkClear(void) {
    D_800A97BC_main = NULL;
}

// Plays a sound effect with default settings. Returns its channel.
s32 HuSndSePlay(s32 soundNo) {
    return HuSndSePlayEx(soundNo, 0);
}

typedef struct {
    /* 0x00 */ s8 partNum;
    /* 0x01 */ u8 priority;
} UnkAudioInfo;

s32 HuSndSeChanAlloc(s32, s32, s32, s32);

// Plays a sound effect with optional settings. A sound with several parts takes several linked
// channels.
s32 HuSndSePlayEx(s32 soundNo, UnkAudioPlayParams *params) {
    s32 ids[4];
    SfxWork *audio;
    SfxChannel *entry;
    UnkAudioInfo *info;
    s32 group;
    s32 i;
    s32 n;
    s32 id;

    audio = HuSndSeWorkGet();
    if (audio == NULL) {
        return 0;
    }
    if (soundNo >= audio->soundNum) {
        return -1;
    }
    info = (UnkAudioInfo *)audio->soundTbl[soundNo];
    if (info == NULL) {
        return -1;
    }
    id = -1;
    if (params != NULL && (params->flags & 0x100)) {
        id = params->channel;
    }
    group = 0;
    if (params != NULL && (params->flags & 0x200)) {
        group = params->group;
    }
    ids[0] = HuSndSeChanAlloc(soundNo, 0, id, group);
    if (ids[0] < 0) {
        return -1;
    }
    HuSndSeChanSetup(soundNo, ids[0], 0xFF, params);
    entry = &audio->channels[ids[0]];
    n = 0;
    for (i = info->partNum - 1; i > 0; i--) {
        id = ids[i] = HuSndSeChanAlloc(soundNo, i, -1, group);
        if (id >= 0) {
            HuSndSeChanSetup(soundNo, id, info->priority, params);
            audio->channels[id].links[0].value = (s8)ids[0];
            audio->channels[id].links[0].startNo = entry->startNo;
            entry->links[n].value = id;
            entry->links[n].startNo = audio->channels[id].startNo;
            n++;
        }
    }
    entry->priority = info->priority;
    for (i = info->partNum - 1; i > 0; i--) {
        if (ids[i] >= 0) {
            HuSndSeCmdPush(ids[i], 1, i);
        }
    }
    HuSndSeCmdPush(ids[0], 1, n * 16);
    return ids[0];
}

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 groupSize;
    /* 0x02 */ u16 channelMask;
    /* 0x04 */ char unk4[4];
} UnkAudioVoiceRec; // size: 0x8

typedef struct {
    /* 0x00 */ s8 partNum;
    /* 0x01 */ u8 priority;
    /* 0x02 */ char unk2[6];
    /* 0x08 */ UnkAudioVoiceRec parts[1];
} UnkAudioVoiceInfo;

typedef struct {
    /* 0x00 */ s32 n;
    /* 0x04 */ s8 ids[20];
} UnkVoiceList; // size: 0x18

// Chooses a channel: a free one, else one it has the priority to take over. Returns -1 if none.
// mode selects a player's group of channels.
s32 HuSndSeChanAlloc(s32 soundNo, s32 partNo, s32 id, s32 group) {
    SfxWork *audio = HuSndSeWorkGet();
    UnkAudioVoiceInfo *info = (UnkAudioVoiceInfo *)audio->soundTbl[soundNo];
    u32 mask = info->parts[partNo].channelMask;
    UnkVoiceList freeList;
    UnkVoiceList sameList;
    UnkVoiceList otherList;
    SfxChannel *e;
    s32 count;
    s32 i;
    s32 j;
    u32 best;

    if (id >= 0) {
        if (id < audio->channelNum) {
            e = &audio->channels[id];
            if (e->state >= 2 && info->priority < (u8)e->priority) {
                return -1;
            }
            return id;
        }
        return -1;
    }
    if (group != 0) {
        j = (group - 1) * (info->parts[partNo].groupSize & 0xF);
        mask <<= j;
    }
    freeList.n = sameList.n = otherList.n = 0;
    i = ((mask & 0x1F) == 0) ? 5 : 0;
    count = 0;
    for (; i < audio->channelNum && mask != 0; i++) {
        j = 1 << i;
        if (mask & j) {
            e = &audio->channels[i];
            if (e->state >= 2) {
                if (e->soundNo == soundNo) {
                    sameList.ids[sameList.n++] = i;
                } else {
                    otherList.ids[otherList.n++] = i;
                }
            } else {
                freeList.ids[freeList.n++] = i;
            }
            count++;
            mask &= ~j;
        }
    }
    if (count >= 2) {
        for (j = 0; j < sameList.n; j++) {
            e = &audio->channels[sameList.ids[j]];
            if (e->state == 3 && e->soundNo == soundNo) {
                return -1;
            }
        }
    }
    if (freeList.n != 0) {
        return freeList.ids[0];
    }
    if (otherList.n != 0) {
        if (otherList.n == 1) {
            i = otherList.ids[0];
            if (info->priority >= (u8)audio->channels[i].priority) {
                return i;
            }
        } else {
            for (i = 0; i < otherList.n - 1; i++) {
                best = audio->channels[otherList.ids[i]].startNo;
                for (j = i + 1; j < otherList.n; j++) {
                    e = &audio->channels[otherList.ids[j]];
                    if (e->startNo < best) {
                        best = e->startNo;
                        mask = otherList.ids[i];
                        otherList.ids[i] = otherList.ids[j];
                        otherList.ids[j] = mask;
                    }
                }
            }
            for (j = 0; j < otherList.n; j++) {
                i = otherList.ids[j];
                if (info->priority >= (u8)audio->channels[i].priority) {
                    return i;
                }
            }
        }
    }
    if (sameList.n != 0) {
        best = audio->channels[sameList.ids[0]].startNo;
        i = 0;
        for (j = 1; j < sameList.n; j++) {
            e = &audio->channels[sameList.ids[j]];
            if (e->startNo < best) {
                best = e->startNo;
                i = j;
            }
        }
        return sameList.ids[i];
    }
    return -1;
}

typedef struct {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 angle;
    /* 0x08 */ f32 distance;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
} UnkAudioFxParams;

void HuSndSe3DApply(s32, UnkAudioFxParams *);

// Prepares a channel for a sound and applies the optional settings.
void HuSndSeChanSetup(s32 soundNo, s32 channel, u8 priority, UnkAudioPlayParams *params) {
    UnkAudioFxParams fx;
    SfxWork *audio;
    SfxChannel *entry;

    audio = HuSndSeWorkGet();
    HuSndSeCmdPush(channel, 0, 0);
    entry = &audio->channels[channel];
    entry->state = 3;
    entry->startNo = audio->startCount++;
    entry->priority = priority;
    entry->linkNum = 0;
    entry->unkA4 = entry->unkA8 = 0.0f;
    entry->soundNo = soundNo;
    if (params != NULL) {
        if (params->flags & 1) {
            entry->vol = params->vol;
            HuSndSeCmdPush(channel, 2, params->vol);
        }
        if (params->flags & 2) {
            entry->pan = params->pan;
            HuSndSeCmdPush(channel, 7, params->pan);
        }
        if (params->flags & 4) {
            entry->pitch = params->pitch;
            HuSndSeCmdPush(channel, 5, params->pitch);
        }
        if (params->flags & 8) {
            entry->fxMix = params->fxMix;
            HuSndSeCmdPush(channel, 9, params->fxMix);
        }
        fx.flags = 0;
        if (params->flags & 0x20) {
            fx.flags = 2;
            fx.distance = params->distance;
        }
        if (params->flags & 0x10) {
            fx.flags |= 1;
            fx.angle = params->angle;
        }
        if (params->flags & 0x40) {
            fx.flags |= 0x10;
            fx.unk0C = params->unk24;
        }
        if (params->flags & 0x80) {
            fx.flags |= 0x20;
            fx.unk10 = params->unk28;
        }
        if (fx.flags & 0x33) {
            HuSndSe3DApply(channel, &fx);
        }
    }
}

// Returns the number of sound effects.
s16 HuSndSeNumGet(void) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio == NULL) {
        return 0;
    }
    return audio->soundNum;
}

// Returns how many channels are busy.
s32 HuSndSeBusyNumGet(void) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio == NULL) {
        return 0;
    }
    return audio->busyNum;
}

// Returns a channel's state (below 2 means it is not playing).
s32 HuSndSeStateGet(s32 channel) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio == NULL) {
        return 0;
    }
    return audio->channels[channel].state;
}

// Returns the channel playing the sound, or -1.
s32 HuSndSeChanFind(s32 soundNo) {
    SfxWork *audio = HuSndSeWorkGet();
    SfxChannel *entry;
    s32 i;

    if (audio == NULL) {
        return 0;
    }
    for (i = 0; i < audio->channelNum; i++) {
        entry = &audio->channels[i];
        if (entry->state >= 2 && entry->soundNo == soundNo && entry->partNo == 0) {
            return i;
        }
    }
    return -1;
}

// Returns byte 3 of a sound effect's table entry.
u8 func_800079CC_main(s32 soundNo) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio == NULL) {
        return 0;
    }
    return audio->soundTbl[soundNo][3];
}

// Returns the default volume, pitch, pan and reverb amount.
void HuSndSeDefaultGet(s32 *dst) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio != NULL) {
        dst[1] = audio->defVol;
        dst[2] = audio->defPitch;
        dst[3] = audio->defPan;
        dst[4] = audio->defFxMix;
    }
}

typedef struct {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 vol;
    /* 0x08 */ s32 pitch;
    /* 0x0C */ s32 pan;
    /* 0x10 */ s32 fxMix;
} UnkStruct_80007A60;

// Sets the defaults named by the flags.
void HuSndSeDefaultSet(UnkStruct_80007A60 *defaults) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio != NULL) {
        if (defaults->flags & 1) {
            audio->defVol = defaults->vol;
        }
        if (defaults->flags & 4) {
            audio->defPitch = defaults->pitch;
        }
        if (defaults->flags & 2) {
            audio->defPan = defaults->pan;
        }
        if (defaults->flags & 8) {
            audio->defFxMix = defaults->fxMix;
        }
    }
}

// Sets the volume applied to all sound effects.
void HuSndSeMasterVolSet(s32 vol) {
    if (HuSndSeWorkGet() != NULL) {
        HuSndSeCmdPush(0, 3, vol);
    }
}

// Sets a channel's volume (all channels if negative).
void HuSndSeVolSet(s32 channel, s32 vol) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio != NULL) {
        if (channel < 0) {
            for (channel = 0; channel < audio->channelNum; channel++) {
                audio->channels[channel].vol = vol;
            }
            HuSndSeCmdPush(0, 4, vol);
        } else {
            audio->channels[channel].vol = vol;
            HuSndSeCmdPush(channel, 2, vol);
        }
    }
}

// Sets a channel's pitch offset (all channels if negative).
void HuSndSePitchSet(s32 channel, s32 pitch) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio != NULL) {
        if (channel < 0) {
            for (channel = 0; channel < audio->channelNum; channel++) {
                audio->channels[channel].pitch = pitch;
            }
            HuSndSeCmdPush(0, 6, pitch);
        } else {
            audio->channels[channel].pitch = pitch;
            HuSndSeCmdPush(channel, 5, pitch);
        }
    }
}

// Sets a channel's pan (all channels if negative).
void HuSndSePanSet(s32 channel, s32 pan) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio != NULL) {
        if (channel < 0) {
            for (channel = 0; channel < audio->channelNum; channel++) {
                audio->channels[channel].pan = pan;
            }
            HuSndSeCmdPush(0, 8, pan);
        } else {
            audio->channels[channel].pan = pan;
            HuSndSeCmdPush(channel, 7, pan);
        }
    }
}

// Sets a channel's reverb amount (all channels if negative).
void HuSndSeFxMixSet(s32 channel, s32 fxMix) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio != NULL) {
        if (channel < 0) {
            for (channel = 0; channel < audio->channelNum; channel++) {
                audio->channels[channel].fxMix = fxMix;
            }
            HuSndSeCmdPush(0, 10, fxMix);
        } else {
            audio->channels[channel].fxMix = fxMix;
            HuSndSeCmdPush(channel, 9, fxMix);
        }
    }
}

// Stops a channel, or all of them if negative.
void HuSndSeStop(s32 channel) {
    SfxWork *audio = HuSndSeWorkGet();
    SfxChannel *entry;
    s32 i;

    if (audio != NULL) {
        audio->lockF = 1;
        if (channel < 0) {
            HuSndSeCmdPush(0, 12, 0);
            for (i = 0; i < audio->channelNum; i++) {
                entry = &audio->channels[i];
                if (entry->state >= 2) {
                    entry->state = 1;
                }
            }
        } else {
            entry = &audio->channels[channel];
            if (entry->state >= 2) {
                HuSndSeCmdPush(channel, 11, 0);
                entry->state = 1;
            }
        }
        audio->lockF = 0;
    }
}

// Fades all sound effects out over the given frames, then stops them.
void HuSndSeFadeOutAll(s32 frames) {
    if (HuSndSeWorkGet() != NULL) {
        HuSndSeCmdPush(0, 0xD, frames);
    }
}

// Returns the frames left in the fade of all sound effects.
s32 HuSndSeFadeTimeGet(void) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio == NULL) {
        return 0;
    }
    return audio->fadeTimer;
}

// Pauses all sound effects.
void HuSndSePauseAll(void) {
    SfxWork *audio = HuSndSeWorkGet();
    SfxChannel *entry;
    s32 i;

    if (audio != NULL && audio->pauseVol >= 0x7F) {
        HuSndSeCmdPush(0, 14, 0);
        audio->lockF = 1;
        for (i = 0; i < D_800A97BC_main->channelNum; i++) {
            entry = &D_800A97BC_main->channels[i];
            if (entry->state >= 2) {
                entry->state = 2;
            }
        }
        audio->lockF = 0;
    }
}

// Resumes paused sound effects, fading in over the given frames.
void HuSndSeResumeAll(s32 frames) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio != NULL && audio->pauseVol != 0x7F) {
        HuSndSeCmdPush(0, 0xF, frames);
    }
}

typedef struct UnkAudioParams {
    /* 0x00 */ u32 flags;
    /* 0x04 */ char unk04[2];
    /* 0x06 */ s16 listenerAngle;
    /* 0x08 */ f32 nearDist;
    /* 0x0C */ f32 farDist;
    /* 0x10 */ f32 panNearDist;
    /* 0x14 */ f32 panRange;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ char unk20[2];
    /* 0x22 */ s16 unk22;
} UnkAudioParams;

// Sets the listener angle and distance limits used for positioned sounds.
void HuSndSe3DConfigSet(UnkAudioParams *params) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio != NULL) {
        if (params->flags & 1) {
            audio->listenerAngle = params->listenerAngle;
        }
        if (params->flags & 2) {
            audio->nearDist = params->nearDist;
        }
        if (params->flags & 4) {
            audio->farDist = params->farDist;
        }
        if (params->flags & 8) {
            audio->panNearDist = params->panNearDist;
        }
        if (params->flags & 0x10) {
            audio->panRange = params->panRange;
        }
        if (params->flags & 0x20) {
            audio->unk450 = params->unk18;
        }
        if (params->flags & 0x40) {
            audio->unk454 = params->unk1C;
        }
        if (params->flags & 0x80) {
            audio->unk44E = params->unk22;
        }
    }
}

// Turns a sound's distance into volume and its angle into pan.
void HuSndSe3DApply(s32 channel, UnkAudioFxParams *params) {
    SfxWork *audio = HuSndSeWorkGet();
    f32 dist;
    f32 range;
    s32 val;

    if (audio == NULL) {
        return;
    }
    if (params->flags & 2) {
        dist = params->distance;
        if (dist < 0.0f) {
            dist = -dist;
        }
        dist -= audio->nearDist;
        if (dist < 0.0f) {
            dist = 0.0f;
        }
        range = audio->farDist - audio->nearDist;
        val = 0;
        if (dist <= range) {
            val = (range - dist) * 128.0f / range;
            if (val >= 0x80) {
                val = 0x7F;
            }
        }
        HuSndSeCmdPush(channel, 0x10, val);
    }
    if (params->flags & 1) {
        val = audio->listenerAngle + params->angle;
        if (val >= 360) {
            val -= 360;
        }
        if (val >= 181) {
            val = 360 - val;
        }
        val = (val * 128) / 180;
        if (val >= 0x80) {
            val = 0x7F;
        }
        range = audio->panRange;
        if (range != 0.0f) {
            dist = params->distance;
            if (dist < 0.0f) {
                dist = -dist;
            }
            dist -= audio->panNearDist;
            if (dist < 0.0f) {
                dist = 0.0f;
            }
            if (dist < range) {
                val = 64.0f - (64 - val) * (dist / range);
            }
        }
        HuSndSeCmdPush(channel, 0x11, val);
    }
}
