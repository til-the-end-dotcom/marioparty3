#include "common.h"
#include "PR/synthInternals.h"

typedef struct {
    /* 0x00 */ char filter[0x14];
    /* 0x14 */ void *state;
    /* 0x18 */ void *lstate;
    /* 0x1C */ char unk1C[0x14];
    /* 0x30 */ ALDMAproc dma;
    /* 0x34 */ void *dmaState;
    /* 0x38 */ s32 sample;
    /* 0x3C */ s32 lastsam;
    /* 0x40 */ s32 first;
    /* 0x44 */ s32 memin;
} ALLoadFilter;
void alAdpcmPull(void);
void alLoadParam(void);

typedef struct {
    /* 0x00 */ char filter[0x14];
    /* 0x14 */ void *state;
    /* 0x18 */ s16 pan;
    /* 0x1A */ s16 volume;
    /* 0x1C */ s16 cvolL;
    /* 0x1E */ s16 cvolR;
    /* 0x20 */ s16 dryamt;
    /* 0x22 */ s16 wetamt;
    /* 0x24 */ u16 lratl;
    /* 0x26 */ s16 lratm;
    /* 0x28 */ s16 ltgt;
    /* 0x2A */ u16 rratl;
    /* 0x2C */ s16 rratm;
    /* 0x2E */ s16 rtgt;
    /* 0x30 */ s32 delta;
    /* 0x34 */ s32 segEnd;
    /* 0x38 */ s32 first;
    /* 0x3C */ void *ctrlList;
    /* 0x40 */ void *ctrlTail;
    /* 0x44 */ void *sources;
    /* 0x48 */ s32 motion;
} ALEnvMixer;
void alEnvmixerPull(void);
void alEnvmixerParam(void);

void alFilterNew(void *filter, void *pull, void *param, s32 type);

typedef struct {
    /* 0x00 */ s16 fc;
    /* 0x02 */ s16 fgain;
    /* 0x08 */ union {
        s16 fccoef[16];
        s64 force_aligned;
    } fcvec;
    /* 0x28 */ void *fstate;
    /* 0x2C */ s32 first;
} ALLowPass;

typedef struct {
    /* 0x00 */ char filter[0x14];
    /* 0x14 */ s32 dramout;
    /* 0x18 */ s32 first;
} ALSave;
Acmd *alSavePull(void *filter, s16 *outp, s32 outCount, s32 sampleOffset, Acmd *p);
s32 alSaveParam(void *filter, s32 paramID, void *param);

inline void init_lpfilter(ALLowPass *lp) {
    s32 i, temp;
    s16 fc;
    f64 ffc, fcoef;

    temp = lp->fc * 16384;
    fc = temp >> 15;
    lp->fgain = 16384 - fc;
    lp->first = 1;

    for (i = 0; i < 8; i++) {
        lp->fcvec.fccoef[i] = 0;
    }

    lp->fcvec.fccoef[i++] = fc;
    fcoef = ffc = (f64)fc / 16384;

    for (; i < 16; i++) {
        fcoef *= ffc;
        lp->fcvec.fccoef[i] = (s16)(fcoef * 16384);
    }
}

typedef struct {
    /* 0x00 */ ALFilter filter;
    /* 0x14 */ void *state;
    /* 0x18 */ f32 ratio;
    /* 0x1C */ s32 upitch;
    /* 0x20 */ f32 delta;
    /* 0x24 */ s32 first;
    /* 0x28 */ void *ctrlList;
    /* 0x2C */ void *ctrlTail;
    /* 0x30 */ s32 motion;
} ALFxResampler;

typedef struct {
    /* 0x00 */ u32 input;
    /* 0x04 */ u32 output;
    /* 0x08 */ s16 ffcoef;
    /* 0x0A */ s16 fbcoef;
    /* 0x0C */ s16 gain;
    /* 0x10 */ f32 rsinc;
    /* 0x14 */ f32 rsval;
    /* 0x18 */ f32 rsdelta;
    /* 0x1C */ f32 rsgain;
    /* 0x20 */ ALLowPass *lp;
    /* 0x24 */ ALFxResampler *rs;
} ALDelay;

typedef struct {
    /* 0x00 */ ALFilter filter;
    /* 0x14 */ s16 *base;
    /* 0x18 */ s16 *input;
    /* 0x1C */ u32 length;
    /* 0x20 */ ALDelay *delay;
    /* 0x24 */ u8 section_count;
    /* 0x28 */ void *paramHdl;
} ALFx;

extern s32 al_SMALLROOM_PARAMS[];
extern s32 al_BIGROOM_PARAMS[];
extern s32 al_ECHO_PARAMS[];
extern s32 al_CHORUS_PARAMS[];
extern s32 al_FLANGE_PARAMS[];
extern s32 al_NULL_PARAMS[];

Acmd *alFxPull(void *filter, s16 *outp, s32 outCount, s32 sampleOffset, Acmd *p);
s32 alFxParam(void *filter, s32 paramID, void *param);
s32 alFxParamHdl(void *filter, s32 paramID, void *param);

void alFxNew(ALFx *r, ALSynConfig *c, ALHeap *hp) {
    u16 i, j, k;
    s32 *param = 0;
    ALFilter *f = (ALFilter *)r;
    ALDelay *d;

    alFilterNew(r, 0, alFxParam, AL_FX);
    f->handler = alFxPull;
    r->paramHdl = alFxParamHdl;

    switch (c->fxType) {
        case AL_FX_SMALLROOM:
            param = al_SMALLROOM_PARAMS;
            break;
        case AL_FX_BIGROOM:
            param = al_BIGROOM_PARAMS;
            break;
        case AL_FX_ECHO:
            param = al_ECHO_PARAMS;
            break;
        case AL_FX_CHORUS:
            param = al_CHORUS_PARAMS;
            break;
        case AL_FX_FLANGE:
            param = al_FLANGE_PARAMS;
            break;
        case AL_FX_CUSTOM:
            param = c->params;
            break;
        default:
            param = al_NULL_PARAMS;
            break;
    }

    j = 0;

    r->section_count = param[j++];
    r->length = param[j++];

    r->delay = alHeapDBAlloc(0, 0, hp, r->section_count, sizeof(ALDelay));
    r->base = alHeapDBAlloc(0, 0, hp, r->length, sizeof(s16));
    r->input = r->base;

    for (k = 0; k < r->length; k++) {
        r->base[k] = 0;
    }

    for (i = 0; i < r->section_count; i++) {
        d = &r->delay[i];
        d->input = param[j++];
        d->output = param[j++];
        d->fbcoef = param[j++];
        d->ffcoef = param[j++];
        d->gain = param[j++];

        if (param[j]) {
            d->rsinc = ((((f32)param[j++]) / 1000) * 2.0) / c->outputRate;
            d->rsgain = (((f32)param[j++]) / 173123.404906676) * (d->output - d->input);
            d->rsval = 1.0;
            d->rsdelta = 0.0;
            d->rs = alHeapDBAlloc(0, 0, hp, 1, sizeof(ALFxResampler));
            d->rs->state = alHeapDBAlloc(0, 0, hp, 1, sizeof(RESAMPLE_STATE));
            d->rs->delta = 0.0;
            d->rs->first = 1;
        } else {
            d->rs = 0;
            j++;
            j++;
        }

        if (param[j]) {
            d->lp = alHeapDBAlloc(0, 0, hp, 1, sizeof(ALLowPass));
            d->lp->fstate = alHeapDBAlloc(0, 0, hp, 1, sizeof(POLEF_STATE));
            d->lp->fc = param[j++];
            init_lpfilter(d->lp);
        } else {
            d->lp = 0;
            j++;
        }
    }
}

void alEnvmixerNew(ALEnvMixer *e, ALHeap *hp) {
    alFilterNew(e, alEnvmixerPull, alEnvmixerParam, 4);

    e->state = alHeapDBAlloc(0, 0, hp, 1, 0x50);
    e->first = 1;
    e->motion = AL_STOPPED;
    e->volume = 1;
    e->ltgt = 1;
    e->rtgt = 1;
    e->cvolL = 1;
    e->cvolR = 1;
    e->dryamt = 0;
    e->wetamt = 0;
    e->lratm = 1;
    e->lratl = 0;
    e->lratm = 1;
    e->lratl = 0;
    e->delta = 0;
    e->segEnd = 0;
    e->pan = 0;
    e->ctrlList = NULL;
    e->ctrlTail = NULL;
    e->sources = NULL;
}

void alLoadNew(ALLoadFilter *f, ALDMANew dmaNew, ALHeap *hp) {
    alFilterNew(f, alAdpcmPull, alLoadParam, 0);

    f->state = alHeapDBAlloc(0, 0, hp, 1, 32);
    f->lstate = alHeapDBAlloc(0, 0, hp, 1, 32);
    f->dma = dmaNew(&f->dmaState);
    f->lastsam = 0;
    f->first = 1;
    f->memin = 0;
}

typedef struct {
    /* 0x00 */ char filter[0x14];
    /* 0x14 */ void *state;
    /* 0x18 */ f32 ratio;
    /* 0x1C */ s32 upitch;
    /* 0x20 */ f32 delta;
    /* 0x24 */ s32 first;
    /* 0x28 */ void *ctrlList;
    /* 0x2C */ void *ctrlTail;
    /* 0x30 */ s32 motion;
} ALResamplerView;

void alResamplePull(void);
void alResampleParam(void);

void alResampleNew(ALResamplerView *r, void *hp) {
    alFilterNew(r, alResamplePull, alResampleParam, 1);
    r->state = alHeapDBAlloc(0, 0, hp, 1, 32);
    r->delta = 0.0f;
    r->first = 1;
    r->motion = 0;
    r->ratio = 1.0f;
    r->upitch = 0;
    r->ctrlList = NULL;
    r->ctrlTail = NULL;
}

typedef struct ALBusView {
    /* 0x00 */ char filter[0x14]; // ALFilter
    /* 0x14 */ s32 sourceCount;
    /* 0x18 */ s32 maxSources;
    /* 0x1C */ void **sources;
} ALBusView;

void alAuxBusPull(void);
void alAuxBusParam(void);
void alMainBusPull(void);
void alMainBusParam(void);

void alAuxBusNew(ALBusView *m, void *sources, s32 maxSources) {
    alFilterNew(m, alAuxBusPull, alAuxBusParam, 6);
    m->sourceCount = 0;
    m->maxSources = maxSources;
    m->sources = sources;
}

void alMainBusNew(ALBusView *m, void *sources, s32 maxSources) {
    alFilterNew(m, alMainBusPull, alMainBusParam, 7);
    m->sourceCount = 0;
    m->maxSources = maxSources;
    m->sources = sources;
}

void alSaveNew(ALSave *f) {
    alFilterNew(f, alSavePull, alSaveParam, 3);
    f->dramout = 0;
    f->first = 1;
}
