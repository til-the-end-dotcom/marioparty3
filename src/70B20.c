#include "common.h"

#include "PR/n_libaudio.h"
#include "PR/synthInternals.h"

struct N_PVoice_s {
    /* 0x00 */ char unk00[0x88];
    /* 0x88 */ s32 offset;
};

extern N_ALSynth *n_syn;
ALParam *n_allocParam(void);
s32 n_alEnvmixerParam(void *filter, s32 paramID, void *param);

// libultra alSynStartVoice: start a voice on a wave table.
void n_alSynStartVoice(N_ALVoice *voice, ALWaveTable *w) {
    ALStartParam *update;

    if (voice->pvoice) {
        update = (ALStartParam *)n_allocParam();
        if (!update) {
            return;
        }
        update->delta = n_syn->paramSamples + voice->pvoice->offset;
        update->type = AL_FILTER_START_VOICE;
        update->wave = w;
        update->next = 0;
        update->unity = voice->unityPitch;
        n_alEnvmixerParam(voice->pvoice, AL_FILTER_ADD_UPDATE, update);
    }
}
