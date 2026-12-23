// libultra audio: adding players (clients) to the synthesizer.

#include "common.h"
#include "PR/sndp.h"

// libultra audio: adds a client to the synthesizer's player list.
void n_alSynAddPlayer(ALPlayer *client) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);

    client->samplesLeft = D_800A2884_main->curSamples;
    client->next = D_800A2884_main->head;
    D_800A2884_main->head = client;
    osSetIntMask(mask);
}

// libultra audio: adds a player and remembers it as the sound player.
void n_alSynAddSndPlayer(ALPlayer *client) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);

    client->samplesLeft = D_800A2884_main->curSamples;
    client->next = D_800A2884_main->head;
    D_800A2884_main->head = client;
    if (D_800A2884_main->sndp == NULL) {
        D_800A2884_main->sndp = (ALSndPlayer *)client;
    }
    osSetIntMask(mask);
}

// libultra audio: adds a player and remembers it as one of the two sequence players.
void n_alSynAddSeqPlayer(ALPlayer *client) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);

    client->samplesLeft = D_800A2884_main->curSamples;
    client->next = D_800A2884_main->head;
    D_800A2884_main->head = client;
    if (D_800A2884_main->unk_04 == NULL) {
        D_800A2884_main->unk_04 = client;
    } else if (D_800A2884_main->unk_08 == NULL) {
        D_800A2884_main->unk_08 = client;
    }
    osSetIntMask(mask);
}

typedef struct UnkFxBus70470 {
    /* 0x00 */ char unk00[0x24];
    /* 0x24 */ void *fx[1];
} UnkFxBus70470;

void n_alFxNew(void **fx_ar, ALSynConfig *c, ALHeap *hp);

// libultra audio: creates an effect on a bus.
void *n_alSynAllocFX(s16 bus, ALSynConfig *c, ALHeap *hp) {
    n_alFxNew(&((UnkFxBus70470 *)D_800A2884_main->mainBus)->fx[bus], c, hp);
    return ((UnkFxBus70470 *)D_800A2884_main->mainBus)->fx[bus];
}

typedef struct UnkPVoice70470 {
    /* 0x00 */ ALLink node;
    /* 0x08 */ ALVoice *vvoice;
    /* 0x0C */ char unk0C[0x7C];
    /* 0x88 */ s32 offset;
} UnkPVoice70470;

typedef struct UnkSynthLists70470 {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ ALLink pFreeList;
    /* 0x18 */ ALLink pAllocList;
    /* 0x20 */ ALLink pLameList;
} UnkSynthLists70470;

s32 n_allocatePVoice(UnkPVoice70470 **pvoice, s16 priority);

typedef struct UnkParam70470 {
    /* 0x00 */ struct UnkParam70470 *next;
    /* 0x04 */ s32 delta;
    /* 0x08 */ s16 type;
    /* 0x0A */ s16 unity;
    /* 0x0C */ s32 data;
    /* 0x10 */ s32 moredata;
} UnkParam70470;

UnkParam70470 *n_allocParam(void);
s32 n_alEnvmixerParam(void *e, s32 paramID, void *param);

// libultra audio: allocates a voice, taking one over if none is free.
s32 n_alSynAllocVoice(ALVoice *voice, ALVoiceConfig *vc) {
    UnkPVoice70470 *pvoice = NULL;
    UnkParam70470 *update;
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
            update->delta = D_800A2884_main->paramSamples;
            update->type = 11;
            update->data = 0;
            update->moredata = 0x170;
            n_alEnvmixerParam(voice->pvoice, 3, update);
            update = n_allocParam();
            if (update != NULL) {
                update->delta = D_800A2884_main->paramSamples + pvoice->offset;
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

// libultra audio: picks a physical voice. Returns 1 if it was taken from a lower priority sound.
s32 n_allocatePVoice(UnkPVoice70470 **pvoice, s16 priority) {
    UnkSynthLists70470 *drvr = (UnkSynthLists70470 *)D_800A2884_main;
    ALLink *dl;
    UnkPVoice70470 *pv;
    s32 stolen = 0;

    if ((dl = drvr->pLameList.next) != 0) {
        *pvoice = (UnkPVoice70470 *)dl;
        alUnlink(dl);
        alLink(dl, &((UnkSynthLists70470 *)D_800A2884_main)->pAllocList);
    } else if ((dl = drvr->pFreeList.next) != 0) {
        *pvoice = (UnkPVoice70470 *)dl;
        alUnlink(dl);
        alLink(dl, &((UnkSynthLists70470 *)D_800A2884_main)->pAllocList);
    } else {
        for (dl = drvr->pAllocList.next; dl != 0; dl = dl->next) {
            pv = (UnkPVoice70470 *)dl;
            if ((pv->vvoice->priority <= priority) && (pv->offset == 0)) {
                *pvoice = pv;
                priority = pv->vvoice->priority;
                stolen = 1;
            }
        }
    }
    return stolen;
}
