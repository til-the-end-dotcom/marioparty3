// libultra audio: adding players (clients) to the synthesizer.

#include "common.h"
#include "PR/sndp.h"

// libultra audio: adds a client to the synthesizer's player list.
void n_alSynAddPlayer(ALPlayer *client) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);

    client->samplesLeft = n_syn->curSamples;
    client->next = n_syn->head;
    n_syn->head = client;
    osSetIntMask(mask);
}

// libultra audio: adds a player and remembers it as the sound player.
void n_alSynAddSndPlayer(ALPlayer *client) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);

    client->samplesLeft = n_syn->curSamples;
    client->next = n_syn->head;
    n_syn->head = client;
    if (n_syn->sndp == NULL) {
        n_syn->sndp = (ALSndPlayer *)client;
    }
    osSetIntMask(mask);
}

// libultra audio: adds a player and remembers it as one of the two sequence players.
void n_alSynAddSeqPlayer(ALPlayer *client) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);

    client->samplesLeft = n_syn->curSamples;
    client->next = n_syn->head;
    n_syn->head = client;
    if (n_syn->unk_04 == NULL) {
        n_syn->unk_04 = client;
    } else if (n_syn->unk_08 == NULL) {
        n_syn->unk_08 = client;
    }
    osSetIntMask(mask);
}

typedef struct N_ALAuxBusFxView {
    /* 0x00 */ char unk00[0x24];
    /* 0x24 */ void *fx[1];
} N_ALAuxBusFxView;

void n_alFxNew(void **fx_ar, ALSynConfig *c, ALHeap *hp);

// libultra audio: creates an effect on a bus.
void *n_alSynAllocFX(s16 bus, ALSynConfig *c, ALHeap *hp) {
    n_alFxNew(&((N_ALAuxBusFxView *)n_syn->mainBus)->fx[bus], c, hp);
    return ((N_ALAuxBusFxView *)n_syn->mainBus)->fx[bus];
}

typedef struct N_ALPVoiceView {
    /* 0x00 */ ALLink node;
    /* 0x08 */ ALVoice *vvoice;
    /* 0x0C */ char unk0C[0x7C];
    /* 0x88 */ s32 offset;
} N_ALPVoiceView;

typedef struct N_ALSynthListsView {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ ALLink pFreeList;
    /* 0x18 */ ALLink pAllocList;
    /* 0x20 */ ALLink pLameList;
} N_ALSynthListsView;

s32 n_allocatePVoice(N_ALPVoiceView **pvoice, s16 priority);

typedef struct ALParamView {
    /* 0x00 */ struct ALParamView *next;
    /* 0x04 */ s32 delta;
    /* 0x08 */ s16 type;
    /* 0x0A */ s16 unity;
    /* 0x0C */ s32 data;
    /* 0x10 */ s32 moredata;
} ALParamView;

ALParamView *n_allocParam(void);
s32 n_alEnvmixerParam(void *e, s32 paramID, void *param);

// libultra audio: allocates a voice, taking one over if none is free.
s32 n_alSynAllocVoice(ALVoice *voice, ALVoiceConfig *vc) {
    N_ALPVoiceView *pvoice = NULL;
    ALParamView *update;
    s32 stolen;

    voice->priority = vc->priority;
    voice->unityPitch = vc->unityPitch;
    voice->table = NULL;
    voice->fxBus = vc->fxBus;
    voice->state = AL_STOPPED;
    voice->pvoice = NULL;

    stolen = n_allocatePVoice(&pvoice, vc->priority);

    if (pvoice != NULL) {
        if (stolen) {
            pvoice->offset = 0x228;
            pvoice->vvoice->pvoice = NULL;
            pvoice->vvoice = voice;
            voice->pvoice = (struct PVoice_s *)pvoice;

            update = n_allocParam();
            update->delta = n_syn->paramSamples;
            update->type = 11;
            update->data = 0;
            update->moredata = 0x170;
            n_alEnvmixerParam(voice->pvoice, 3, update);
            update = n_allocParam();
            if (update != NULL) {
                update->delta = n_syn->paramSamples + pvoice->offset;
                update->type = 15;
                update->next = NULL;
                n_alEnvmixerParam(voice->pvoice, 3, update);
            }
        } else {
            pvoice->offset = 0;
            pvoice->vvoice = voice;
            voice->pvoice = (struct PVoice_s *)pvoice;
        }
    }
    return (pvoice != NULL);
}

// libultra audio: picks a physical voice. Returns 1 if it was taken from a sound whose priority is
// not higher.
s32 n_allocatePVoice(N_ALPVoiceView **pvoice, s16 priority) {
    N_ALSynthListsView *drvr = (N_ALSynthListsView *)n_syn;
    ALLink *dl;
    N_ALPVoiceView *pv;
    s32 stolen = 0;

    if ((dl = drvr->pLameList.next) != 0) {
        *pvoice = (N_ALPVoiceView *)dl;
        alUnlink(dl);
        alLink(dl, &((N_ALSynthListsView *)n_syn)->pAllocList);
    } else if ((dl = drvr->pFreeList.next) != 0) {
        *pvoice = (N_ALPVoiceView *)dl;
        alUnlink(dl);
        alLink(dl, &((N_ALSynthListsView *)n_syn)->pAllocList);
    } else {
        for (dl = drvr->pAllocList.next; dl != 0; dl = dl->next) {
            pv = (N_ALPVoiceView *)dl;
            if ((pv->vvoice->priority <= priority) && (pv->offset == 0)) {
                *pvoice = pv;
                priority = pv->vvoice->priority;
                stolen = 1;
            }
        }
    }
    return stolen;
}
