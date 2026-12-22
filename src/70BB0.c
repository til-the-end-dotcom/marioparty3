#include "common.h"

#include "PR/sndp.h"
#include "PR/synthInternals.h"

typedef struct UnkPVoice70BB0 {
    /* 0x00 */ char unk00[0x88];
    /* 0x88 */ s32 offset;
} UnkPVoice70BB0;

typedef struct UnkVoice70BB0 {
    /* 0x00 */ ALLink node;
    /* 0x08 */ UnkPVoice70BB0 *pvoice;
} UnkVoice70BB0;

ALParam *n_allocParam(void);
s32 n_alEnvmixerParam(void *filter, s32 paramID, void *param);

// libultra audio: queues a stop for a voice.
void n_alSynStopVoice(UnkVoice70BB0 *v) {
    ALParam *update;

    if (v->pvoice) {
        update = n_allocParam();
        if (update) {
            update->delta = D_800A2884_main->paramSamples + v->pvoice->offset;
            update->type = AL_FILTER_STOP_VOICE;
            update->next = 0;
            n_alEnvmixerParam(v->pvoice, AL_FILTER_ADD_UPDATE, update);
        }
    }
}
