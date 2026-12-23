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
void n_freePVoice(struct N_PVoice_s *pvoice);

// Give a voice's physical voice back, at once or through a queued free update.
void n_alSynFreeVoice(N_ALVoice *voice) {
    ALFreeParam *update;

    if (voice->pvoice) {
        if (voice->pvoice->offset) {
            update = (ALFreeParam *)n_allocParam();
            if (!update) {
                return;
            }
            update->delta = n_syn->paramSamples + voice->pvoice->offset;
            update->type = AL_FILTER_FREE_VOICE;
            update->pvoice = (struct PVoice_s *)voice->pvoice;
            n_alEnvmixerParam(voice->pvoice, AL_FILTER_ADD_UPDATE, update);
        } else {
            n_freePVoice(voice->pvoice);
        }
        voice->pvoice = 0;
    }
}
