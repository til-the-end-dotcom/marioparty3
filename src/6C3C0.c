// libultra audio: the synthesizer driver, which builds each audio frame.

#include "common.h"
#include "PR/sndp.h"

typedef struct N_ALAuxBusInitView {
    /* 0x00 */ char unk00[0x14];
    /* 0x14 */ s32 sourceCount;
    /* 0x18 */ s32 maxSources;
    /* 0x1C */ void **sources;
    /* 0x20 */ void *fx;
} N_ALAuxBusInitView; // size 0x44

typedef struct N_ALMainBusView {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ void *handler;
} N_ALMainBusView; // size 0x14

typedef struct N_ALPVoiceInitView {
    /* 0x00 */ ALLink node;
    /* 0x08 */ void *vvoice;
    /* 0x0C */ char unk0C[0x80];
} N_ALPVoiceInitView; // size 0x8C

typedef struct N_ALParamNodeView {
    /* 0x00 */ struct N_ALParamNodeView *next;
    /* 0x04 */ char unk04[0x18];
} N_ALParamNodeView; // size 0x1C

typedef struct N_ALSynthView {
    /* 0x00 */ ALPlayer *head;
    /* 0x04 */ ALPlayer *seqp1;
    /* 0x08 */ ALPlayer *seqp2;
    /* 0x0C */ ALPlayer *sndp;
    /* 0x10 */ ALLink pFreeList;
    /* 0x18 */ ALLink pAllocList;
    /* 0x20 */ ALLink pLameList;
    /* 0x28 */ s32 paramSamples;
    /* 0x2C */ s32 curSamples;
    /* 0x30 */ void *dma;
    /* 0x34 */ ALHeap *heap;
    /* 0x38 */ N_ALParamNodeView *paramList;
    /* 0x3C */ N_ALMainBusView *mainBus;
    /* 0x40 */ N_ALAuxBusInitView *auxBus;
    /* 0x44 */ s32 numPVoices;
    /* 0x48 */ s32 maxAuxBusses;
    /* 0x4C */ s32 outputRate;
    /* 0x50 */ s32 maxOutSamples;
    /* 0x54 */ s32 sv_dramout;
    /* 0x58 */ s32 sv_first;
} N_ALSynthView;

#define synth ((N_ALSynthView *)n_syn)

void *alHeapDBAlloc(u8 *file, s32 line, ALHeap *hp, s32 num, s32 size);
void *n_alSynAllocFX(s16 bus, ALSynConfig *c, ALHeap *hp);
void n_alN_PVoiceNew(void *pv, void *dma, ALHeap *hp);
Acmd *n_alAuxBusPull(s32 sampleOffset, Acmd *cmdList);
Acmd *n_alFxPull(s32 sampleOffset, Acmd *p);

// libultra audio: initializes the synthesizer, its buses, voices and parameter list.
void n_alSynNew(ALSynConfig *c) {
    s32 i;
    N_ALPVoiceInitView *pv;
    N_ALPVoiceInitView *pvoices;
    ALHeap *hp = c->heap;
    N_ALParamNodeView *params;
    N_ALParamNodeView *paramPtr;

    synth->head = NULL;
    synth->seqp1 = NULL;
    synth->seqp2 = NULL;
    synth->sndp = NULL;
    synth->numPVoices = c->maxPVoices;
    synth->curSamples = 0;
    synth->paramSamples = 0;
    synth->outputRate = c->outputRate;
    synth->maxOutSamples = 0xB8;
    synth->dma = c->dmaproc;
    synth->sv_dramout = 0;
    synth->sv_first = 1;

    synth->auxBus = alHeapDBAlloc(0, 0, hp, 1, 0x44);
    synth->auxBus->sourceCount = 0;
    synth->auxBus->maxSources = c->maxPVoices;
    synth->auxBus->sources = alHeapDBAlloc(0, 0, hp, c->maxPVoices, sizeof(void *));

    synth->mainBus = alHeapDBAlloc(0, 0, hp, 1, 0x14);

    if (c->fxType != AL_FX_NONE) {
        synth->auxBus->fx = n_alSynAllocFX(0, c, hp);
        synth->mainBus->handler = n_alFxPull;
    } else {
        synth->mainBus->handler = n_alAuxBusPull;
    }

    synth->pFreeList.next = 0;
    synth->pFreeList.prev = 0;
    synth->pLameList.next = 0;
    synth->pLameList.prev = 0;
    synth->pAllocList.next = 0;
    synth->pAllocList.prev = 0;

    pvoices = alHeapDBAlloc(0, 0, hp, c->maxPVoices, 0x8C);
    for (i = 0; i < c->maxPVoices; i++) {
        pv = &pvoices[i];
        alLink((ALLink *)pv, &synth->pFreeList);
        pv->vvoice = 0;
        n_alN_PVoiceNew(pv, synth->dma, hp);
        synth->auxBus->sources[synth->auxBus->sourceCount++] = pv;
    }

    params = alHeapDBAlloc(0, 0, hp, c->maxUpdates, sizeof(N_ALParamNodeView));
    synth->paramList = 0;
    for (i = 0; i < c->maxUpdates; i++) {
        paramPtr = &params[i];
        paramPtr->next = synth->paramList;
        synth->paramList = paramPtr;
    }
    synth->heap = hp;
}

s32 n_nextSampleTime(ALPlayer **client);
s32 n_timeToSamplesNoRound(s32 micros);
void n_collectPVoices(void);
Acmd *n_alSavePull(s32 sampleOffset, Acmd *cmdList);

// libultra audio: builds one audio frame's command list, running players that are due.
Acmd *n_alAudioFrame(Acmd *cmdList, s32 *cmdLen, s16 *outBuf, s32 outLen) {
    ALPlayer *client;
    Acmd *cmdlEnd = cmdList;
    Acmd *cmdPtr;
    s32 nOut;
    s16 *lOutBuf = outBuf;

    if (synth->head == NULL) {
        *cmdLen = 0;
        return cmdList;
    }

    for (synth->paramSamples = n_nextSampleTime(&client);
         synth->paramSamples - synth->curSamples < outLen;
         synth->paramSamples = n_nextSampleTime(&client)) {
        synth->paramSamples &= ~0xF;
        client->samplesLeft += n_timeToSamplesNoRound((*client->handler)(client));
    }

    synth->paramSamples &= ~0xF;

    while (outLen > 0) {
        nOut = MIN(synth->maxOutSamples, outLen);
        cmdPtr = cmdlEnd;
        synth->sv_dramout = (s32)lOutBuf;
        cmdlEnd = n_alSavePull(synth->curSamples, cmdPtr);
        outLen -= nOut;
        lOutBuf += nOut << 1;
        synth->curSamples += nOut;
    }
    *cmdLen = (s32)(cmdlEnd - cmdList);
    n_collectPVoices();
    return cmdlEnd;
}

// libultra audio: takes a parameter block from the free list.
ALLink *n_allocParam(void) {
    ALLink *p = NULL;

    if (n_syn->unk_38 != NULL) {
        p = n_syn->unk_38;
        n_syn->unk_38 = p->next;
        p->next = NULL;
    }
    return p;
}

// libultra audio: returns a parameter block to the free list.
void n_freeParam(ALLink *p) {
    p->next = n_syn->unk_38;
    n_syn->unk_38 = p;
}

// libultra audio: moves finished voices back to the free list.
void n_collectPVoices(void) {
    ALLink *dl;

    while ((dl = n_syn->unk_20.next) != NULL) {
        alUnlink(dl);
        alLink(dl, (ALLink *)n_syn->unk_10);
    }
}

// libultra audio: queues a voice to be collected.
void n_freePVoice(ALLink *pvoice) {
    alUnlink(pvoice);
    alLink(pvoice, &n_syn->unk_20);
}

// libultra audio: converts microseconds to samples.
inline s32 n_timeToSamplesNoRound(s32 micros) {
    f32 tmp = ((f32)micros) * n_syn->outputRate / 1000000.0 + 0.5;

    return (s32)tmp;
}

// libultra audio: converts microseconds to samples, rounded down to 16.
s32 n_timeToSamples(s32 micros) {
    return n_timeToSamplesNoRound(micros) & ~0xF;
}

// libultra audio: finds the player that needs to run next.
s32 n_nextSampleTime(ALPlayer **client) {
    s32 pDelta = 0x7FFFFFFF;
    s32 d;

    *client = NULL;
    if (synth->sndp != NULL) {
        d = synth->sndp->samplesLeft - synth->curSamples;
        if (d < pDelta) {
            *client = synth->sndp;
            pDelta = d;
        }
    }
    if (synth->seqp1 != NULL) {
        d = synth->seqp1->samplesLeft - synth->curSamples;
        if (d < pDelta) {
            *client = synth->seqp1;
            pDelta = d;
        }
    }
    if (synth->seqp2 != NULL) {
        if (synth->seqp2->samplesLeft - synth->curSamples < pDelta) {
            *client = synth->seqp2;
        }
    }
    return (*client)->samplesLeft;
}
