#include "common.h"

#include "PR/sndp.h"
#include "PR/synthInternals.h"

typedef struct N_ALPVoiceOffsetView {
    /* 0x00 */ char unk00[0x88];
    /* 0x88 */ s32 offset;
} N_ALPVoiceOffsetView;

typedef struct N_ALVoiceView {
    /* 0x00 */ ALLink node;
    /* 0x08 */ N_ALPVoiceOffsetView *pvoice;
} N_ALVoiceView;

ALParam *n_allocParam(void);
s32 n_alEnvmixerParam(void *filter, s32 paramID, void *param);

// libultra audio: queues a stop for a voice.
void n_alSynStopVoice(N_ALVoiceView *v) {
    ALParam *update;

    if (v->pvoice) {
        update = n_allocParam();
        if (update) {
            update->delta = n_syn->paramSamples + v->pvoice->offset;
            update->type = AL_FILTER_STOP_VOICE;
            update->next = 0;
            n_alEnvmixerParam(v->pvoice, AL_FILTER_ADD_UPDATE, update);
        }
    }
}
